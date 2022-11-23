#ifndef CHUNKEDMAP_HPP
#define CHUNKEDMAP_HPP

#include "cache.hpp"

namespace stf { namespace sdb {

class STF_EXPORT ChunkedMapT
{
    const std::string mChunksFileName;
    const stf::Vec2d Size;
    IChunk *mChunk = nullptr;
    CacheT mCache{mChunksFileName, Size, mChunk};

public:

    ChunkedMapT(int w, int h, IChunk *chunk, const std::string &fileName = "chunks.dat")
        : mChunksFileName{fileName},
          Size{w,h},
          mChunk{chunk}
    {
        FILE *fileIsEyist = std::fopen(mChunksFileName.c_str(), "r+b");
        if(fileIsEyist == (FILE*)false) {
            FILE *file = std::fopen(mChunksFileName.c_str(), "wb");
            for(int y = 0; y < h; ++y) {
                for(int x = 0; x < w; ++x) {
                    stf::Vec2d chunkPos = stf::Vec2d(x,y);
                    uint8_t isNull = true;
                    uint8_t chunkmem[mChunk->sizeOfSelf()];
                    memset(chunkmem, '.', sizeof(chunkmem));

                    std::fwrite(&isNull, sizeof(uint8_t), 1, file);
                    std::fwrite(&chunkPos, sizeof(stf::Vec2d), 1, file);
                    std::fwrite(chunkmem, sizeof(chunkmem), 1, file);
                }
            }
            ++mCache.saveCount();
            std::fclose(file);
        }
        ++mCache.saveCount();
        std::fclose(fileIsEyist);
    }

    IChunk *operator [](const stf::Vec2d &pos)
    {
        stf::Vec2d chunkBeginPos = pos / stf::Vec2d(mChunk->size().x, mChunk->size().y);
        if(pos.x < 0 || pos.y < 0 || pos.x > Size.x * mChunk->size().x - 1 || pos.y > Size.y * mChunk->size().y - 1)
            return nullptr;
        return preload(chunkBeginPos)->mChunk;
    }

    CacheT &cache()
    {
        return mCache;
    }

    stf::sdb::ICell *at(const stf::Vec2d &pos)
    {
        IChunk *chunk = (*this)[pos];
        if(chunk != nullptr)
            return chunk->at({pos});
        return nullptr;
    }

private:

    ChunkRecordT *preload(const stf::Vec2d &pos)
    {
        return mCache.load(pos);
    }
};
}}
#endif // CHUNKEDMAP_HPP
