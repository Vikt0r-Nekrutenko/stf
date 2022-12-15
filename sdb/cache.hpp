#ifndef CACHE_HPP
#define CACHE_HPP

#include <list>
#include <cstring>
#include <chrono>
#include "chunkrecord.hpp"

namespace stf { namespace sdb {

#define CACHE_REC_LIFE_TIME 10'000
#define CACHE_REC_ACTIVE_OP 30

class STF_EXPORT Cache
{
    typedef struct _CacheRecord
    {
        ChunkRecord mChunkRec;
        size_t mCalls = 0;
        size_t mHits  = 0;
        time_t mLifeTime = CACHE_REC_LIFE_TIME;
        bool   mIsActive = true;
    } CacheRecord;

    std::list<CacheRecord> mL1;

    FILE *mChunksFile;
    stf::Vec2d mSize {0,0};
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

    ~Cache();

    void init(FILE *chunksFile, const stf::Vec2d &fileSize, IChunk *chunk);
    void update(const time_t deltaTime);
    void drop();

    ChunkRecord *load(const stf::Vec2d &pos);
    ChunkRecord *put(const stf::Vec2d &pos, stf::sdb::ICell *cell);

    const std::list<CacheRecord> &chunksTable() const;

    size_t &IOCount();
    size_t &loadCount();
    size_t &saveCount();

    size_t cacheSize() const;
    size_t memUsage() const;
    size_t IOCount() const;
    size_t cacheMisses() const;
    size_t cacheHits() const;
    size_t cacheCalls() const;
    size_t newOperationsCount() const;
    size_t deleteOperationsCount() const;
    time_t loadTime() const;
};

}}

#endif // CACHE_HPP
