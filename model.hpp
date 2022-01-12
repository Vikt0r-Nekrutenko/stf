#ifndef MODEL_HPP
#define MODEL_HPP

#include "fieldsallocator.hpp"
#include <cstdio>

namespace stf {

class STF_EXPORT Model
{
public:
    Model(const char *dbFileName);
    void save();
    void load(uint32_t id);

    inline FieldsAllocator& alloc() { return m_alloc; }

protected:

    FieldsAllocator m_alloc;
    FILE *m_db_file = nullptr;
};

}
#endif // MODEL_HPP
