#ifndef FIELDS_HPP
#define FIELDS_HPP

#include "model.hpp"
#include "utils.hpp"
#include <cstring>


namespace stf {

constexpr unsigned MAX_CHAR_S_SIZE = 32;
constexpr unsigned MAX_CHAR_M_SIZE = 128;
constexpr unsigned MAX_CHAR_L_SIZE = 256;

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

template<unsigned FieldSize = 0>
class STF_EXPORT CharField : public Field<char, FieldSize>
{
public:
    CharField(Model *model) : Field<char, FieldSize>(model) { }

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

class STF_EXPORT CharSmallField : public CharField<MAX_CHAR_S_SIZE>
{
public:
    CharSmallField(Model *model) : CharField<MAX_CHAR_S_SIZE>(model) { }
};

class STF_EXPORT CharMediumField : public CharField<MAX_CHAR_M_SIZE>
{
public:
    CharMediumField(Model *model) : CharField<MAX_CHAR_M_SIZE>(model) { }
};

class STF_EXPORT CharLargeField : public CharField<MAX_CHAR_L_SIZE>
{
public:
    CharLargeField(Model *model) : CharField<MAX_CHAR_L_SIZE>(model) { }
};

class STF_EXPORT IntField : public Field<int>
{
public:
    IntField(Model *model) : Field<int>(model) { }
    using Field<int>::operator=;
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
