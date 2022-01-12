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

template<typename T> class Field
{
public:
    Field(Model *model)
    {
        m_ptr = (T *)model->alloc().allocate(sizeof (T));
    }

    virtual T operator = (const T val)
    {
        return (*m_ptr = val);
    }

    virtual T operator () ()
    {
        return *m_ptr;
    }

public:
    T *m_ptr = nullptr;
};

class STF_EXPORT IntField : public Field<int>
{
public:
    IntField(Model *model)
        : Field<int>(model)
    {}
};

class STF_EXPORT UIntField : public Field<unsigned> {
public:
    UIntField(Model *model)
        : Field<unsigned>(model)
    {}
};

}
#endif // MODEL_HPP
