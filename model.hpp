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

class IntField
{
public:
    IntField(Model *model)
    {
        m_ptr = (int *)model->alloc().allocate(sizeof(int));
    }

    int operator = (const int val)
    {
        *m_ptr = val;
        return *m_ptr;
    }

    int operator () ()
    {
        return *m_ptr;
    }
private:
    int *m_ptr;
};

}
#endif // MODEL_HPP
