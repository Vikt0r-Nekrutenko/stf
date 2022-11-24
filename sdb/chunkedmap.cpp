#include "chunkedmap.hpp"
#include "renderer.hpp"

stf::sdb::ChunkedMap::ChunkedMap(const Vec2d &size, IChunk *chunk, const bool isRecreate, const std::string &fileName)
    : mChunksFileName{fileName},
      Size{size},
      mChunk{chunk}
{
    FILE *fileIsEyist = std::fopen(mChunksFileName.c_str(), "r+b");
    stf::Renderer::log << stf::endl << "Chunks file exist!";
    if(fileIsEyist == (FILE*)false || isRecreate) {
        stf::Renderer::log << stf::endl << "Chunks file created!";
        std::fclose(fileIsEyist);

        FILE *file = std::fopen(mChunksFileName.c_str(), "wb");
        for(int y = 0; y < size.y; ++y) {
            for(int x = 0; x < size.x; ++x) {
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
        return;
    }
    ++mCache.saveCount();
    std::fclose(fileIsEyist);
}

stf::sdb::IChunk *stf::sdb::ChunkedMap::operator [](const Vec2d &pos)
{
    stf::Vec2d chunkBeginPos = pos / stf::Vec2d(mChunk->size().x, mChunk->size().y);
    if(pos.x < 0 || pos.y < 0 || pos.x > Size.x * mChunk->size().x - 1 || pos.y > Size.y * mChunk->size().y - 1)
        return nullptr;
    return preload(chunkBeginPos)->mChunk;
}

stf::sdb::Cache &stf::sdb::ChunkedMap::cache()
{
    return mCache;
}

stf::sdb::ICell *stf::sdb::ChunkedMap::at(const Vec2d &pos)
{
    IChunk *chunk = (*this)[pos];
    if(chunk != nullptr)
        return chunk->at({pos});
    return nullptr;
}

stf::sdb::ChunkRecord *stf::sdb::ChunkedMap::preload(const Vec2d &pos)
{
    return mCache.load(pos);
}
