#ifndef VECTORFIELDS_HPP
#define VECTORFIELDS_HPP

#include "model.hpp"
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
        m_ptr = (int *)model->alloc({fid, (uint16_t)v.size()}).allocate(sizeof(T) * v.size());

        for (size_t i = 0; i < v.size(); ++i) {
            std::memcpy(&m_ptr[i], &v.data()[i], sizeof(T));
        }
    }

    std::vector<T> operator()()
    {
        std::vector<T> v;
        for(uint16_t i = 0; i < m_size; ++i) {
            v.push_back(m_ptr[i]);
        }
        return v;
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
            throw std::length_error("vectors lenght is not equal");
        }
        for (size_t i = 0; i < v.size(); ++i) {
            std::memcpy(&m_ptr[i], &v.data()[i], sizeof(T));
        }
    }

protected:

    T *m_ptr = nullptr;
    uint16_t m_size = 0;
};

class STF_EXPORT IntVecField : public _VecField<int, FieldID::INTF>
{
public:
    IntVecField(Model *model, const uint32_t size) : _VecField(model, size) {}
    IntVecField(Model *model, const std::vector<int>& v) : _VecField(model, v) {}
    using _VecField<int, FieldID::INTF>::operator=;
};

class STF_EXPORT FloatVecField : public _VecField<float, FieldID::FLOATF>
{
public:
    FloatVecField(Model *model, const uint32_t size) : _VecField(model, size) {}
    FloatVecField(Model *model, const std::vector<float>& v) : _VecField(model, v) {}
    using _VecField<float, FieldID::FLOATF>::operator=;
};

}}

#endif // VECTORFIELDS_HPP
