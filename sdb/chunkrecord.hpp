#ifndef CHUNKRECORD_HPP
#define CHUNKRECORD_HPP

#include "chunk.hpp"

namespace stf { namespace sdb {

struct ChunkRecord
{
    stf::Vec2d mPos {0,0};
    IChunk *mChunk {nullptr};

    ChunkRecord& load(const std::string &fileName, const size_t offset);
    ChunkRecord& save(const std::string &fileName, const size_t offset);
};
}}
#endif // CHUNKRECORD_HPP
