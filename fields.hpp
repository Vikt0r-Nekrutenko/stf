#ifndef FIELDS_HPP
#define FIELDS_HPP

#include "model.hpp"
#include "utils.hpp"
#include <cstring>


namespace stf {

constexpr unsigned MAX_CHAR_S_SIZE = 32;
constexpr unsigned MAX_CHAR_M_SIZE = 128;
constexpr unsigned MAX_CHAR_L_SIZE = 256;

template<typename T, unsigned TSize = 0>
class _Field
{
protected:
    _Field(Model *model)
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

    T *m_ptr = nullptr;
};

template<unsigned FieldSize>
class _CharField : public _Field<char, FieldSize>
{
protected:
    _CharField(Model *model) : _Field<char, FieldSize>(model) { }

    char *operator =(const char *val)
    {
        if(std::strlen(val) >= FieldSize) {
            throw "char field is too long";
        }
        strcpy(this->m_ptr, val);
        return this->m_ptr;
    }

    char *operator ()() const
    {
        return this->m_ptr;
    }
};

class STF_EXPORT CharSmallField : public _CharField<MAX_CHAR_S_SIZE>
{
public:
    CharSmallField(Model *model) : _CharField<MAX_CHAR_S_SIZE>(model) { }
};

class STF_EXPORT CharMediumField : public _CharField<MAX_CHAR_M_SIZE>
{
public:
    CharMediumField(Model *model) : _CharField<MAX_CHAR_M_SIZE>(model) { }
};

class STF_EXPORT CharLargeField : public _CharField<MAX_CHAR_L_SIZE>
{
public:
    CharLargeField(Model *model) : _CharField<MAX_CHAR_L_SIZE>(model) { }
};

class STF_EXPORT IntField : public _Field<int>
{
public:
    IntField(Model *model) : _Field<int>(model) { }
    using _Field<int>::operator=;
};

class STF_EXPORT FloatField : public _Field<float>
{
public:
    FloatField(Model *model) : _Field<float>(model) { }
    using _Field<float>::operator=;
};

class STF_EXPORT DateTimeField : public _Field<Time>
{
public:
    DateTimeField(Model *model) : _Field<Time>(model) { }
    using _Field<Time>::operator=;
};

}

#endif // FIELDS_HPP
