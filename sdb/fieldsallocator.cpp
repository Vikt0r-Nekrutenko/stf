#include "fieldsallocator.hpp"
#include <cstdio>
#include <cstring>
#include <exception>

stf::sdb::FieldsAllocator::FieldsAllocator()
{
    memset(m_mem, 0, MAX_FIELDS_SIZE);
}

void *stf::sdb::FieldsAllocator::allocate(uint32_t size)
{
    uint32_t newOffset = m_offset + size;
    if(newOffset >= MAX_FIELDS_SIZE) {
        throw "Memory isn't enouth";
    }
    void *block = m_mem + m_offset;
    m_offset = newOffset;
    return block;
}

void stf::sdb::FieldsAllocator::info() const
{
    std::printf("Allocator [%x] size [%u]byte\n"
                "Offset [%x]: [%u]byte\n"
                "Memory [%x]\n", this, sizeof(*this), &m_offset, m_offset, m_mem);

    for(uint32_t i = 0u; i < MAX_FIELDS_SIZE; ++i) {
        if(i % 4 == 0) printf("\t");
        if(i % 8 == 0) printf("\n%x\t", m_mem + i);
        if(m_mem[i] < 0xf) printf("0");

        printf("%x ", m_mem[i]);
    }
    printf("\n\n");
}
