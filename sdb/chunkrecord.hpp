#ifndef CHUNKRECORD_HPP
#define CHUNKRECORD_HPP

#include "chunk.hpp"

namespace stf { namespace sdb {

struct ChunkRecord
{
    stf::Vec2d mPos {0,0};
    IChunk *mChunk {nullptr};

    ChunkRecord& load(FILE *file, const size_t offset);
    ChunkRecord& save(FILE *file, const size_t offset);
};
}}
#endif // CHUNKRECORD_HPP
