#ifndef NUMERICFIELDS_HPP
#define NUMERICFIELDS_HPP

#include "basefields.hpp"

namespace stf { namespace sdb {

class STF_EXPORT IntField : public _Field<int>
{
public:
    IntField(Model *model) : _Field<int>()
    {
        m_ptr = (int *)model->alloc({FieldID::INTF, 1}).allocate(sizeof (int));
    }
    using _Field<int>::operator=;
};

class STF_EXPORT FloatField : public _Field<float>
{
public:
    FloatField(Model *model) : _Field<float>()
    {
        m_ptr = (float *)model->alloc({FieldID::FLOATF, 1}).allocate(sizeof (float));
    }
    using _Field<float>::operator=;
};

class STF_EXPORT DateTimeField : public _Field<Time>
{
public:
    DateTimeField(Model *model) : _Field<Time>()
    {
        m_ptr = (Time *)model->alloc({FieldID::TIMEF, 1}).allocate(sizeof (Time));
    }
    using _Field<Time>::operator=;
};

}}

#endif // NUMERICFIELDS_HPP
