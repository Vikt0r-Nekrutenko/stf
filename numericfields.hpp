#ifndef NUMERICFIELDS_HPP
#define NUMERICFIELDS_HPP

#include "basefields.hpp"

namespace stf { namespace sdb {

class STF_EXPORT IntField : public _Field<int, FieldID::INTF>
{
public:
    IntField(Model *model) : _Field<int, FieldID::INTF>(model) { }
    using _Field<int, FieldID::INTF>::operator=;
};

class STF_EXPORT FloatField : public _Field<float, FieldID::FLOATF>
{
public:
    FloatField(Model *model) : _Field<float, FieldID::FLOATF>(model) { }
    using _Field<float, FieldID::FLOATF>::operator=;
};

class STF_EXPORT DateTimeField : public _Field<Time, FieldID::TIMEF>
{
public:
    DateTimeField(Model *model) : _Field<Time, FieldID::TIMEF>(model) { }
    using _Field<Time, FieldID::TIMEF>::operator=;
};

}}

#endif // NUMERICFIELDS_HPP
