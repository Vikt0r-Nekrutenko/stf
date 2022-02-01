#ifndef PTRFIELDS_HPP
#define PTRFIELDS_HPP

#include "basefields.hpp"

namespace stf { namespace sdb {

template<typename T, FieldID fid, unsigned TSize = 0>
class _FieldPtr
{
protected:

    T m_ptr = nullptr;

public:

    _FieldPtr(Model *model)
    {
        m_ptr = (T)model->alloc({fid, TSize}).allocate(TSize);
    }

    T operator () ()
    {
        return m_ptr;
    }

    const T operator () () const
    {
        return m_ptr;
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

    bool isNotEq(const char* str) const
    {
        return strcmp(this->m_ptr, str);
    }

    bool isLt(const char* str) const
    {
        return strcmp(this->m_ptr, str) > 1 ? false : true;
    }

    bool isGt(const char* str) const
    {
        return strcmp(this->m_ptr, str) < 1 ? false : true;
    }
};

class STF_EXPORT CharSmallField : public _CharField<FieldID::SCHARF, MAX_CHAR_S_SIZE>
{
public:
    CharSmallField(Model *model) : _CharField<FieldID::SCHARF, MAX_CHAR_S_SIZE>(model) { }
    using _CharField<FieldID::SCHARF, MAX_CHAR_S_SIZE>::operator=;
};

class STF_EXPORT CharMediumField : public _CharField<FieldID::MCHARF, MAX_CHAR_M_SIZE>
{
public:
    CharMediumField(Model *model) : _CharField<FieldID::MCHARF, MAX_CHAR_M_SIZE>(model) { }
    using _CharField<FieldID::MCHARF, MAX_CHAR_M_SIZE>::operator=;
};

class STF_EXPORT CharLargeField : public _CharField<FieldID::LCHARF, MAX_CHAR_L_SIZE>
{
public:
    CharLargeField(Model *model) : _CharField<FieldID::LCHARF, MAX_CHAR_L_SIZE>(model) { }
    using _CharField<FieldID::LCHARF, MAX_CHAR_L_SIZE>::operator=;
};

}}
#endif // PTRFIELDS_HPP
