#ifndef MODEL_HPP
#define MODEL_HPP

#include "fieldsallocator.hpp"
#include <cstdio>

namespace stf {

class STF_EXPORT Model
{
public:
    Model(const char *dbFileName);
    void save() const;

protected:
    FieldsAllocator m_alloc;
    FILE *m_db_file = nullptr;
};

}

#endif // MODEL_HPP
