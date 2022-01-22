#ifndef FIELDS_HPP
#define FIELDS_HPP

#include "model.hpp"
#include "utils.hpp"
#include <cstring>


namespace stf {

constexpr unsigned MAX_CHAR_S_SIZE = 32;
constexpr unsigned MAX_CHAR_M_SIZE = 128;
constexpr unsigned MAX_CHAR_L_SIZE = 256;

template<typename T, FieldID fid, unsigned TSize = 0>
class _Field
{
protected:
    _Field(Model *model)
    {
        m_ptr = (T *)model->alloc(fid).allocate(TSize ? TSize : sizeof (T));
    }

    virtual T operator = (const T val)
    {
        return (*m_ptr = val);
    }

    T *m_ptr = nullptr;

public:

    virtual T operator () ()
    {
        return *m_ptr;
    }

    const T& operator () () const
    {
        return *m_ptr;
    }

    bool operator == (const T& val) const
    {
        return *m_ptr == val;
    }

    bool operator == (const _Field& f) const
    {
        return *m_ptr == *f.m_ptr;
    }

    bool isEq(const T& v) const {
        if(*m_ptr == v)
            return true;
        return false;
    }
};

template<typename T, FieldID fid, unsigned TSize = 0>
class _FieldPtr
{
protected:
    _FieldPtr(Model *model)
    {
        m_ptr = (T)model->alloc(fid).allocate(TSize);
    }

    T m_ptr = nullptr;

public:

    T operator () ()
    {
        return m_ptr;
    }

    const T operator () () const
    {
        return m_ptr;
    }

    bool operator == (const T val) const
    {
        return memcmp(m_ptr, val, TSize);
    }

    bool operator == (const _FieldPtr& f) const
    {
        return memcmp(m_ptr, f.m_ptr, TSize);
    }
};


template<FieldID fid, unsigned FieldSize>
class _CharField : public _FieldPtr<char *, fid, FieldSize>
{
public:
    _CharField(Model *model) : _FieldPtr<char *, fid, FieldSize>(model) { }

    char* operator = (const char* val)
    {
        if(std::strlen(val) >= FieldSize) {
            throw "char field is too long";
        }
        strcpy(this->m_ptr, val);
        return this->m_ptr;
    }

    bool isEq(const char* str) const
    {
        return !strcmp(this->m_ptr, str);
    }
};

class STF_EXPORT CharSmallField : public _CharField<FieldID::SCHARF, MAX_CHAR_S_SIZE>
{
public:
    CharSmallField(Model *model) : _CharField<FieldID::SCHARF, MAX_CHAR_S_SIZE>(model) { }
    using _FieldPtr<char *, FieldID::SCHARF, MAX_CHAR_S_SIZE>::operator==;
    using _CharField<FieldID::SCHARF, MAX_CHAR_S_SIZE>::operator=;
};

class STF_EXPORT CharMediumField : public _CharField<FieldID::MCHARF, MAX_CHAR_M_SIZE>
{
public:
    CharMediumField(Model *model) : _CharField<FieldID::MCHARF, MAX_CHAR_M_SIZE>(model) { }
};

class STF_EXPORT CharLargeField : public _CharField<FieldID::LCHARF, MAX_CHAR_L_SIZE>
{
public:
    CharLargeField(Model *model) : _CharField<FieldID::LCHARF, MAX_CHAR_L_SIZE>(model) { }
};

class STF_EXPORT IntField : public _Field<int, FieldID::INTF>
{
public:
    IntField(Model *model) : _Field<int, FieldID::INTF>(model) { }
    using _Field<int, FieldID::INTF>::operator=;
    using _Field<int, FieldID::INTF>::isEq;
};

class STF_EXPORT FloatField : public _Field<float, FieldID::FLOATF>
{
public:
    FloatField(Model *model) : _Field<float, FieldID::FLOATF>(model) { }
    using _Field<float, FieldID::FLOATF>::operator=;
};

class STF_EXPORT DateTimeField : public _Field<Time, FieldID::DATEF>
{
public:
    DateTimeField(Model *model) : _Field<Time, FieldID::DATEF>(model) { }
    using _Field<Time, FieldID::DATEF>::operator=;
};

}

#endif // FIELDS_HPP
