#ifndef CHUNKRECORD_HPP
#define CHUNKRECORD_HPP

#include "chunk.hpp"

namespace stf { namespace sdb {

struct ChunkRecordT
{
    stf::Vec2d mPos {0,0};
    IChunk *mChunk {nullptr};

    ChunkRecordT& load(const std::string &fileName, const size_t offset);
    ChunkRecordT& save(const std::string &fileName, const size_t offset);
};
}}
#endif // CHUNKRECORD_HPP
