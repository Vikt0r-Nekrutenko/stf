#ifndef FIELDSALLOCATOR_HPP
#define FIELDSALLOCATOR_HPP

#include "global.hpp"
#include <cstdint>

namespace stf {

constexpr uint32_t MAX_FIELDS_SIZE = 1024;

class STF_EXPORT FieldsAllocator
{
public:
    FieldsAllocator();
    void *allocate(uint32_t size);
    void info() const;

private:

    uint8_t m_mem[MAX_FIELDS_SIZE];
    uint32_t m_offset = 0u;
};

}

#endif // FIELDSALLOCATOR_HPP
