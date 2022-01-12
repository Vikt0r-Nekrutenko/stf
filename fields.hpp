#ifndef FIELDS_HPP
#define FIELDS_HPP

#include "model.hpp"
#include "utils.hpp"

namespace stf {

constexpr unsigned MAX_CHAR_FIELD_SIZE = 256;

template<typename T, unsigned TSize = 0> class Field
{
public:
    Field(Model *model)
    {
        m_ptr = (T *)model->alloc().allocate(TSize ? TSize : sizeof (T));
    }

    virtual T operator = (const T val)
    {
        return (*m_ptr = val);
    }

    virtual T operator () ()
    {
        return *m_ptr;
    }

protected:
    T *m_ptr = nullptr;
};

class STF_EXPORT IntField : public Field<int>
{
public:
    IntField(Model *model) : Field<int>(model) { }
    using Field<int>::operator=;
};

class STF_EXPORT CharField : public Field<char, MAX_CHAR_FIELD_SIZE>
{
public:

    CharField(Model *model) : Field<char, MAX_CHAR_FIELD_SIZE>(model) { }
    char* operator = (const char *val);
    char* operator () () const;
};

class STF_EXPORT FloatField : public Field<float>
{
public:
    FloatField(Model *model) : Field<float>(model) { }
    using Field<float>::operator=;
};

class STF_EXPORT DateTimeField : public Field<Time>
{
public:
    DateTimeField(Model *model) : Field<Time>(model) { }
    using Field<Time>::operator=;
};

}

#endif // FIELDS_HPP
