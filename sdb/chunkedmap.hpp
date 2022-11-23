#ifndef CHUNKEDMAP_HPP
#define CHUNKEDMAP_HPP

#include "chunkrecord.hpp"
#include <list>
#include <cstring>
#include <chrono>

namespace stf { namespace sdb {

#define CACHE_REC_LIFE_TIME 10'000

template<class IChunkT> struct CacheT
{
    struct CacheRecord
    {
        ChunkRecordT<IChunkT> mChunkRec;
        size_t mCalls = 0;
        size_t mHits  = 0;
        time_t mLifeTime = CACHE_REC_LIFE_TIME;
        bool   mIsActive = true;
    };

    std::list<CacheRecord> mL1;

    std::string mChunksFileName;
    const stf::Vec2d Size;
    size_t mL1Size = 9;
    size_t mL2Size = 18;
    size_t mIOCount = 0;
    size_t mCacheMisses = 1;
    size_t mCacheHits = 1;
    size_t mNewOp = 0;
    size_t mDelOp = 0;
    time_t loadT = 0;

    CacheT(const std::string &chunksFileName, const stf::Vec2d &fileSize)
        : mChunksFileName{chunksFileName},
          Size {fileSize}
    { }

    void update(const time_t deltaTime)
    {
        for(auto i = mL1.begin(); i != mL1.end(); ) {
            if(i->mHits - i->mCalls > 30) {
                i->mIsActive = false;
            }
            if(i->mLifeTime < 0) {
                ++mDelOp;
                delete i->mChunkRec.mChunk;
                i = mL1.erase(i);
                --mL1Size;
            } else {
                --i->mCalls;
                i->mLifeTime -= deltaTime;
                ++i;
            }
        }
    }

    ChunkRecordT<IChunkT> *load(const stf::Vec2d &pos)
    {
        using namespace std::chrono;
        auto t1 = high_resolution_clock::now();

        for(auto i = mL1.begin(); i != mL1.end(); ++i) {
            if(i->mChunkRec.mPos == pos) {
                ++mCacheHits;
                i->mCalls = i->mHits = mCacheHits;
                i->mLifeTime = CACHE_REC_LIFE_TIME;
                i->mIsActive = true;
                return &i->mChunkRec;
        }}

        ++mCacheMisses;
        size_t offset = Size.y * pos.y + pos.x;

        for(auto i = mL1.begin(); i != mL1.end(); ++i) {
            if(i->mIsActive == false) {
                ++mIOCount;
                i->mIsActive = true;
                i->mLifeTime = CACHE_REC_LIFE_TIME;
                return &i->mChunkRec.load(mChunksFileName, offset);
        }}

        if(mL1.size() >= mL1Size) {
            ++mL1Size;
        }

        ++mNewOp;
        mL1.push_back({{{0,0}, new IChunkT}, cacheCalls(), cacheCalls(), CACHE_REC_LIFE_TIME, true});

        ++mIOCount;
        ChunkRecordT<IChunkT> *result = &mL1.back().mChunkRec.load(mChunksFileName, offset);

        auto t2 = high_resolution_clock::now();
        loadT = duration_cast<microseconds>(t2 - t1).count();
        return result;
    }

    IChunkT *put(const stf::Vec2d &pos, stf::sdb::ICell *cell)
    {
        stf::Vec2d chunkBeginPos = pos / stf::Vec2d(IChunkT().size().x, IChunkT().size().y);
        size_t offset = Size.y * chunkBeginPos.y + chunkBeginPos.x;
        for(CacheRecord &i : mL1) {
            if(i.mChunkRec.mPos == chunkBeginPos) {
                i.mChunkRec.mChunk->put(pos, cell);
                i.mChunkRec.save(mChunksFileName, offset);
                ++mIOCount;
                return i.mChunkRec.mChunk;
        }}
        return nullptr;
    }

    size_t cacheSize() const
    {
        return mL1.size();
    }

    size_t memUsage() const
    {
        return mL1.size() * (IChunkT().sizeOfSelf() + sizeof(stf::Vec2d) + sizeof(uint8_t));
    }

    size_t IOCount() const
    {
        return mIOCount;
    }

    size_t cacheMisses() const
    {
        return mCacheMisses;
    }

    size_t cacheHits() const
    {
        return mCacheHits;
    }

    size_t cacheCalls() const
    {
        return mCacheHits + mCacheMisses;
    }
};

template<class IChunkT> class STF_EXPORT ChunkedMapT
{
    const std::string mChunksFileName;
    const stf::Vec2d Size;
    CacheT<IChunkT> mCache{mChunksFileName, Size};
    size_t mCacheSize = 9;
    size_t mIOCount = 0;
    size_t mCacheMisses = 1;
    size_t mCacheHits = 1;

public:

    ChunkedMapT(int w, int h, const std::string &fileName = "chunks.dat")
        : mChunksFileName{fileName},
          Size{w,h}
    {
        FILE *fileIsEyist = std::fopen(mChunksFileName.c_str(), "r+b");
        if(fileIsEyist == (FILE*)false) {
            FILE *file = std::fopen(mChunksFileName.c_str(), "wb");
            for(int y = 0; y < h; ++y) {
                for(int x = 0; x < w; ++x) {
                    stf::Vec2d chunkPos = stf::Vec2d(x,y);
                    uint8_t isNull = true;
                    uint8_t chunkmem[IChunkT().sizeOfSelf()];
                    memset(chunkmem, '.', sizeof(chunkmem));

                    std::fwrite(&isNull, sizeof(uint8_t), 1, file);
                    std::fwrite(&chunkPos, sizeof(stf::Vec2d), 1, file);
                    std::fwrite(chunkmem, sizeof(chunkmem), 1, file);
                }
            }
            ++mIOCount;
            std::fclose(file);
        }
        ++mIOCount;
        std::fclose(fileIsEyist);
    }

    IChunkT *operator [](const stf::Vec2d &pos)
    {
        stf::Vec2d chunkBeginPos = pos / stf::Vec2d(IChunkT().size().x, IChunkT().size().y);
        if(pos.x < 0 || pos.y < 0 || pos.x > Size.x * IChunkT().size().x - 1 || pos.y > Size.y * IChunkT().size().y - 1)
            return nullptr;
        return preload(chunkBeginPos)->mChunk;
    }

    CacheT<IChunkT> &cache()
    {
        return mCache;
    }

    stf::sdb::ICell *at(const stf::Vec2d &pos)
    {
        IChunkT *chunk = (*this)[pos];
        if(chunk != nullptr)
            return chunk->at({pos});
        return nullptr;
    }

private:

    ChunkRecordT<IChunkT> *preload(const stf::Vec2d &pos)
    {
        return mCache.load(pos);
    }
};
}}
#endif // CHUNKEDMAP_HPP
