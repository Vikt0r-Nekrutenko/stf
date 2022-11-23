#ifndef CHUNKEDMAP_HPP
#define CHUNKEDMAP_HPP

#include "cache.hpp"

namespace stf { namespace sdb {

template<class IChunkT, const uint32_t ChunkWitdth, const uint32_t ChunkHeight> class STF_EXPORT ChunkedMapT
{
    const std::string mChunksFileName;
    const stf::Vec2d Size;
    CacheT<IChunkT, ChunkWitdth, ChunkHeight> mCache{mChunksFileName, Size};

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
            ++mCache.saveCount();
            std::fclose(file);
        }
        ++mCache.saveCount();
        std::fclose(fileIsEyist);
    }

    IChunkT *operator [](const stf::Vec2d &pos)
    {
        stf::Vec2d chunkBeginPos = pos / stf::Vec2d(ChunkWitdth, ChunkHeight);
        if(pos.x < 0 || pos.y < 0 || pos.x > Size.x * (int)ChunkWitdth - 1 || pos.y > Size.y * (int)ChunkHeight - 1)
            return nullptr;
        return preload(chunkBeginPos)->mChunk;
    }

    CacheT<IChunkT, ChunkWitdth, ChunkHeight> &cache()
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
