#ifndef FIELDSALLOCATOR_HPP
#define FIELDSALLOCATOR_HPP

#include "global.hpp"
#include <cstdint>

namespace stf { namespace sdb {

constexpr uint32_t MAX_FIELDS_SIZE = 1024;

class STF_EXPORT FieldsAllocator
{
public:
    FieldsAllocator();
    void *allocate(uint32_t size);
    void info() const;

    inline uint8_t* mem() { return m_mem; }
    inline const uint32_t& offset() const { return  m_offset; }

private:

    uint8_t m_mem[MAX_FIELDS_SIZE];
    uint32_t m_offset = 0u;
};

}}

#endif // FIELDSALLOCATOR_HPP
