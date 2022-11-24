#include "cache.hpp"

stf::sdb::Cache::Cache(const std::string &chunksFileName, const Vec2d &fileSize, IChunk *chunk)
    : mChunksFileName{chunksFileName},
      Size {fileSize},
      mChunk{chunk}
{ }

stf::sdb::Cache::~Cache()
{
    for(auto &rec : mL1) {
        rec.mChunkRec.save(mChunksFileName, Size.x * rec.mChunkRec.mPos.y + rec.mChunkRec.mPos.x);
        delete rec.mChunkRec.mChunk;
    }
}

void stf::sdb::Cache::update(const time_t deltaTime)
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

stf::sdb::ChunkRecord *stf::sdb::Cache::load(const Vec2d &pos)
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
    ChunkRecord *result = &mL1.back().mChunkRec.load(mChunksFileName, offset);

    auto t2 = high_resolution_clock::now();
    mLoadT = duration_cast<microseconds>(t2 - t1).count();
    return result;
}

stf::sdb::ChunkRecord *stf::sdb::Cache::put(const Vec2d &pos, ICell *cell)
{
    stf::Vec2d chunkBeginPos = pos / stf::Vec2d(mChunk->size().x, mChunk->size().y);
    size_t offset = Size.y * chunkBeginPos.y + chunkBeginPos.x;
    for(CacheRecord &i : mL1) {
        if(i.mChunkRec.mPos == chunkBeginPos) {
            i.mChunkRec.mChunk->put(pos, cell);
            i.mChunkRec.save(mChunksFileName, offset);
            ++mSaveCount;
            return &i.mChunkRec;
        }}
    return nullptr;
}

const std::list<stf::sdb::Cache::CacheRecord> &stf::sdb::Cache::chunksTable() const
{
    return mL1;
}

size_t stf::sdb::Cache::cacheSize() const
{
    return mL1.size();
}

size_t stf::sdb::Cache::memUsage() const
{
    return mL1.size() * (mChunk->sizeOfSelf() + sizeof(stf::Vec2d) + sizeof(uint8_t));
}

size_t stf::sdb::Cache::IOCount() const
{
    return mIOCount;
}

size_t &stf::sdb::Cache::IOCount()
{
    return mIOCount;
}

size_t &stf::sdb::Cache::loadCount()
{
    return mLoadCount;
}

size_t &stf::sdb::Cache::saveCount()
{
    return mSaveCount;
}

size_t stf::sdb::Cache::cacheMisses() const
{
    return mCacheMisses;
}

size_t stf::sdb::Cache::cacheHits() const
{
    return mCacheHits;
}

size_t stf::sdb::Cache::cacheCalls() const
{
    return mCacheHits + mCacheMisses;
}

size_t stf::sdb::Cache::newOperationsCount() const
{
    return mNewOp;
}

size_t stf::sdb::Cache::deleteOperationsCount() const
{
    return mDelOp;
}

time_t stf::sdb::Cache::loadTime() const
{
    return mLoadT;
}
