#ifndef NUMERICFIELDS_HPP
#define NUMERICFIELDS_HPP

#include "basefields.hpp"

namespace stf {

class STF_EXPORT IntField : public _Field<int, FieldID::INTF>
{
public:
    IntField(Model *model) : _Field<int, FieldID::INTF>(model) { }
};

class STF_EXPORT FloatField : public _Field<float, FieldID::FLOATF>
{
public:
    FloatField(Model *model) : _Field<float, FieldID::FLOATF>(model) { }
};

class STF_EXPORT DateTimeField : public _Field<Time, FieldID::TIMEF>
{
public:
    DateTimeField(Model *model) : _Field<Time, FieldID::TIMEF>(model) { }
};

}

#endif // NUMERICFIELDS_HPP
