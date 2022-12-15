#include "chunk.hpp"
#include <cstring>
#include <cmath>

stf::sdb::IChunk::IChunk(const stf::Vec2d &size)
    : Size{size} { }

stf::sdb::IChunk::~IChunk()
{
    for(size_t i = 0; i < mArray.size(); ++i){
        delete mArray.at(i);
    }
}

const stf::Vec2d &stf::sdb::IChunk::size() const
{
    return Size;
}

stf::sdb::ICell *stf::sdb::IChunk::put(const stf::Vec2d &pos, ICell *cell)
{
    return mArray[Size.x * std::abs(pos.y % Size.y) + std::abs(pos.x % Size.x)] = cell;
}

stf::sdb::ICell *stf::sdb::IChunk::operator [](const stf::Vec2d &pos)
{
    return mArray[Size.x * std::abs(pos.y % Size.y) + std::abs(pos.x % Size.x)];
}

stf::sdb::ICell *stf::sdb::IChunk::at(const stf::Vec2d &pos)
{
    return mArray[Size.x * std::abs(pos.y % Size.y) + std::abs(pos.x % Size.x)];
}

size_t stf::sdb::IChunk::sizeOfSelf() const
{
    size_t size = 0;
    for(auto &c : mArray)
        size += c->sizeOfSelf();
    return size;
}

stf::sdb::IChunk &stf::sdb::IChunk::save(FILE *file)
{
    for(auto &c : mArray)
        c->save(file);
    return *this;
}

stf::sdb::IChunk &stf::sdb::IChunk::load(FILE *file)
{
    for(auto &c : mArray)
        c->load(file);
    return *this;
}

stf::sdb::IChunk *stf::sdb::IChunk::getNew()
{
    return this;
}
