#include "fieldsallocator.hpp"
#include <iostream>
#include <cstdlib>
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

stf::sdb::DynamicFieldsAllocator::DynamicFieldsAllocator()
{
    m_mem = (uint8_t *)malloc(MAX_FIELDS_SIZE);
    memset(m_mem, 0, MAX_FIELDS_SIZE);
}

stf::sdb::DynamicFieldsAllocator::~DynamicFieldsAllocator()
{
    free(m_mem);
}

void *stf::sdb::DynamicFieldsAllocator::allocate(uint32_t size)
{
    uint32_t newOffset = m_offset + size;
    while(newOffset >= m_capacity) {
        uint8_t *newMem = (uint8_t *)malloc(m_capacity + MAX_FIELDS_SIZE);
        memset(newMem, 0, m_capacity + MAX_FIELDS_SIZE);
        memcpy(newMem, m_mem, m_capacity);
        free(m_mem);
        m_mem = newMem;
        m_capacity += MAX_FIELDS_SIZE;
    }
    void *block = m_mem + m_offset;
    m_offset = newOffset;
    return block;
}

void stf::sdb::DynamicFieldsAllocator::info() const
{
//    std::printf("Allocator [%x] size [%u]byte\n"
//                "Offset [%x]: [%u]byte\n"
//                "Capacity [%x] : [%u]byte\n"
//                "Memory [%x]\n", this, sizeof(*this), &m_offset, m_offset, &m_capacity, m_capacity, m_mem);

    std::cout << "Allocator: [" << std::hex << this << "] size [" << std::dec << sizeof(*this) << "] bytes" << std::endl
              << "Offset: [" << std::hex << &m_offset << "]: " << std::dec << m_offset << "] bytes" << std::endl
              << "Capacity: [" << std::hex << &m_capacity << "]: " << std::dec << m_capacity << "] bytes" << std::endl
              << "Memory [" << std::hex << m_mem << "]" << std::hex << std::endl;

    for(uint32_t i = 0u; i < m_capacity; ++i) {
        if(i % 4 == 0) printf("\t");
        if(i % 8 == 0) printf("\n%x\t", m_mem + i);
        if(m_mem[i] < 0xf) printf("0");

        printf("%x ", m_mem[i]);
    }
    printf("\n\n");

}
