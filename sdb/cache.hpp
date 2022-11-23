#ifndef CACHE_HPP
#define CACHE_HPP

#include <list>
#include <cstring>
#include <chrono>
#include "chunkrecord.hpp"

namespace stf { namespace sdb {

#define CACHE_REC_LIFE_TIME 10'000
#define CACHE_REC_ACTIVE_OP 30

class STF_EXPORT CacheT
{
    struct CacheRecord
    {
        ChunkRecordT mChunkRec;
        size_t mCalls = 0;
        size_t mHits  = 0;
        time_t mLifeTime = CACHE_REC_LIFE_TIME;
        bool   mIsActive = true;
    };

    std::list<CacheRecord> mL1;

    const std::string mChunksFileName;
    const stf::Vec2d Size;
    IChunk *mChunk = nullptr;
    size_t mCacheMisses = 0;
    size_t mCacheHits   = 0;
    size_t mL1Size  = 9;
    size_t mIOCount = 0;
    size_t mLoadCount = 0;
    size_t mSaveCount = 0;
    size_t mNewOp = 0;
    size_t mDelOp = 0;
    time_t mLoadT = 0;

public:

    CacheT(const std::string &chunksFileName, const stf::Vec2d &fileSize, IChunk *chunk)
        : mChunksFileName{chunksFileName},
          Size {fileSize},
          mChunk{chunk}
    { }

    void update(const time_t deltaTime)
    {
        for(auto i = mL1.begin(); i != mL1.end(); ) {
            if(i->mHits - i->mCalls > CACHE_REC_ACTIVE_OP) {
                if(i->mIsActive) {
                    ++mSaveCount;
                    i->mChunkRec.save(mChunksFileName, Size.x * i->mChunkRec.mPos.y + i->mChunkRec.mPos.x);
                }
                i->mIsActive = false;
            }
            if(i->mLifeTime < 0) {
                ++mDelOp;
                ++mSaveCount;
                i->mChunkRec.save(mChunksFileName, Size.x * i->mChunkRec.mPos.y + i->mChunkRec.mPos.x);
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

    ChunkRecordT *load(const stf::Vec2d &pos)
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
                ++mLoadCount;
                i->mIsActive = true;
                i->mLifeTime = CACHE_REC_LIFE_TIME;
                return &i->mChunkRec.load(mChunksFileName, offset);
        }}

        if(mL1.size() >= mL1Size) {
            ++mL1Size;
        }

        ++mNewOp;
        mL1.push_back({ {{0,0}, mChunk->getNew()},
                        cacheCalls(),
                        cacheCalls(),
                        CACHE_REC_LIFE_TIME,
                        true});

        ++mLoadCount;
        ChunkRecordT *result = &mL1.back().mChunkRec.load(mChunksFileName, offset);

        auto t2 = high_resolution_clock::now();
        mLoadT = duration_cast<microseconds>(t2 - t1).count();
        return result;
    }

    IChunk *put(const stf::Vec2d &pos, stf::sdb::ICell *cell)
    {
        stf::Vec2d chunkBeginPos = pos / stf::Vec2d(mChunk->size().x, mChunk->size().y);
        size_t offset = Size.y * chunkBeginPos.y + chunkBeginPos.x;
        for(CacheRecord &i : mL1) {
            if(i.mChunkRec.mPos == chunkBeginPos) {
                i.mChunkRec.mChunk->put(pos, cell);
                i.mChunkRec.save(mChunksFileName, offset);
                ++mSaveCount;
                return i.mChunkRec.mChunk;
        }}
        return nullptr;
    }

    const std::list<CacheRecord> &chunksTable() const
    {
        return mL1;
    }

    size_t cacheSize() const
    {
        return mL1.size();
    }

    size_t memUsage() const
    {
        return mL1.size() * (mChunk->sizeOfSelf() + sizeof(stf::Vec2d) + sizeof(uint8_t));
    }

    size_t IOCount() const
    {
        return mIOCount;
    }

    size_t &IOCount()
    {
        return mIOCount;
    }

    size_t &loadCount()
    {
        return mLoadCount;
    }

    size_t &saveCount()
    {
        return mSaveCount;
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

    size_t newOperationsCount()
    {
        return mNewOp;
    }

    size_t deleteOperationsCount()
    {
        return mDelOp;
    }

    time_t loadTime() const
    {
        return mLoadT;
    }
};

}}

#endif // CACHE_HPP
