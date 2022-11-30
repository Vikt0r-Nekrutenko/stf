#ifndef CHUNKEDMAP_HPP
#define CHUNKEDMAP_HPP

#include "cache.hpp"

namespace stf { namespace sdb {

class STF_EXPORT ChunkedMap
{
    const std::string mChunksFileName;
    const stf::Vec2d Size;
    IChunk *mChunk = nullptr;
    FILE *mChunksFile = nullptr;
    Cache mCache;

public:

    ChunkedMap(const stf::Vec2d &size, IChunk *chunk, const bool isRecreate = false, const std::string &fileName = "chunks.dat");
    ~ChunkedMap();

    IChunk *operator [](const stf::Vec2d &pos);
    stf::sdb::ICell *at(const stf::Vec2d &pos);

    Cache &cache();

private:

    ChunkRecord *preload(const stf::Vec2d &pos);
};
}}
#endif // CHUNKEDMAP_HPP
