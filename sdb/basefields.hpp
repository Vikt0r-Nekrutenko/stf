#ifndef BASEFIELDS_H
#define BASEFIELDS_H

#include "model.hpp"
#include <cstring>


namespace stf { namespace sdb {

constexpr unsigned MAX_CHAR_S_SIZE = 32;
constexpr unsigned MAX_CHAR_M_SIZE = 128;
constexpr unsigned MAX_CHAR_L_SIZE = 256;

template<typename T>
class _Field
{

protected:

    T *m_ptr = nullptr;

public:

    T operator = (const T val)
    {
        return (*m_ptr = val);
    }

    T operator () ()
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

    bool isEq(const T& v) const
    {
        return (*m_ptr == v);
    }

    bool isNotEq(const T& v) const
    {
        return (*m_ptr != v);
    }

    bool isLt(const T& v) const
    {
        return *m_ptr < v;
    }

    bool isLet(const T& v) const
    {
        return *m_ptr <= v;
    }

    bool isGt(const T& v) const
    {
        return *m_ptr > v;
    }

    bool isGet(const T& v) const
    {
        return *m_ptr >= v;
    }

    bool isBt(const T& l, const T& r) const
    {
        return *m_ptr > l && *m_ptr < r;
    }

    bool isBet(const T& l, const T& r) const
    {
        return *m_ptr >= l && *m_ptr <= r;
    }
};

}}

#endif // BASEFIELDS_H
