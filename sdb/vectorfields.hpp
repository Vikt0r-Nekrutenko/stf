#ifndef VECTORFIELDS_HPP
#define VECTORFIELDS_HPP

#include "model.hpp"
#include "basefields.hpp"
#include "vec2d.hpp"
#include <stdexcept>

namespace stf { namespace sdb {

template <class T, FieldID fid>
class _VecField
{
public:
    _VecField(Model *model, const uint16_t size)
        : m_size(size)
    {
        m_ptr = (T *)model->alloc({fid, (uint16_t)size}).allocate(sizeof(T) * size);
    }

    _VecField(Model *model, const std::vector<T>& v)
        : m_size(v.size())
    {
        m_ptr = (T *)model->alloc({fid, m_size}).allocate(sizeof(T) * m_size);
        std::copy(v.begin(), v.end(), m_ptr);
    }

    const std::vector<T> operator()() const
    {
        return std::vector<T>(m_ptr, m_ptr + m_size);
    }

    T& operator[](const uint16_t i)
    {
        if (i >= m_size) {
            throw std::out_of_range("vector operator []");
        }
        return m_ptr[i];
    }

    void operator =(const std::vector<T>& v)
    {
        if(m_size != v.size()) {
            throw std::length_error("lenght of vectors is not equal");
        }
        std::copy(v.begin(), v.end(), m_ptr);
    }

    inline uint16_t size() const
    {
        return m_size;
    }

    inline std::vector<int>::iterator begin()
    {
        return std::vector<int>::iterator(m_ptr);
    }

    inline std::vector<int>::iterator end()
    {
        return std::vector<int>::iterator(m_ptr + m_size);
    }

    bool operator == (const _VecField<T, fid>& v) const
    {
        return std::memcmp(m_ptr, v.m_ptr, sizeof(T) * m_size) == 0;
    }

    bool operator == (const std::vector<T>& v) const
    {
        return !std::memcmp(m_ptr, v.data(), sizeof(T) * m_size) == 0;
    }

    bool operator != (const std::vector<T>& v) const
    {
        return std::memcmp(m_ptr, v.data(), sizeof(T) * m_size) != 0;
    }

    bool isEq(const std::vector<T>& v) const
    {
        return std::memcmp(m_ptr, v.data(), sizeof(T) * m_size) == 0;
    }

    bool isNotEq(const std::vector<T>& v) const
    {
        return std::memcmp(m_ptr, v.data(), sizeof(T) * m_size) != 0;
    }

    bool isContain(const std::vector<T>& v) const
    {
        return std::search(begin(), end(), v.begin(), v.end()) != end();
    }

protected:

    T *m_ptr = nullptr;
    uint16_t m_size = 0;
};

class STF_EXPORT IntVecField : public _VecField<int, FieldID::INTF>
{
public:
    IntVecField(Model *model, const uint32_t size);
    IntVecField(Model *model, const std::vector<int>& v);
    using _VecField<int, FieldID::INTF>::operator=;
};

class STF_EXPORT FloatVecField : public _VecField<float, FieldID::FLOATF>
{
public:
    FloatVecField(Model *model, const uint32_t size);
    FloatVecField(Model *model, const std::vector<float>& v);
    using _VecField<float, FieldID::FLOATF>::operator=;
};

class STF_EXPORT Vec2dVectorField : public _VecField<Vec2d, FieldID::INTF>
{
public:
    Vec2dVectorField(Model *model, const uint32_t size);
    Vec2dVectorField(Model *model, const std::vector<Vec2d> &v);
    using _VecField<Vec2d, FieldID::INTF>::operator=;
};

class STF_EXPORT Vec2fVectorField : public _VecField<Vec2f, FieldID::FLOATF>
{
public:
    Vec2fVectorField(Model *model, const uint32_t size);
    Vec2fVectorField(Model *model, const std::vector<Vec2f> &v);
    using _VecField<Vec2f, FieldID::FLOATF>::operator=;
};

class STF_EXPORT Vec2dField : public _Field<Vec2d>
{
public:
    Vec2dField(Model *model);
    using _Field<Vec2d>::operator=;
};

class STF_EXPORT Vec2fField : public _Field<Vec2f>
{
public:
    Vec2fField(Model *model);
    using _Field<Vec2f>::operator=;
};

}}

#endif // VECTORFIELDS_HPP
