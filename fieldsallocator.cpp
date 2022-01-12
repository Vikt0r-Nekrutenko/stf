#include "fieldsallocator.hpp"
#include <cstring>
#include <exception>

stf::FieldsAllocator::FieldsAllocator()
{
    memset(m_mem, 0, MAX_FIELDS_SIZE);
}

void *stf::FieldsAllocator::allocate(uint32_t size)
{
    uint32_t newOffset = m_offset + size;
    if(newOffset >= MAX_FIELDS_SIZE) {
        throw "Memory isn't enouth";
    }
    void *block = m_mem + m_offset;
    m_offset = newOffset;
    return block;
}
