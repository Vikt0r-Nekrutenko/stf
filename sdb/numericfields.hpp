#ifndef NUMERICFIELDS_HPP
#define NUMERICFIELDS_HPP

#include "basefields.hpp"
#include "time.hpp"

namespace stf { namespace sdb {

class STF_EXPORT IntField : public _Field<int>
{
public:
    IntField(Model *model);
    using _Field<int>::operator=;
};

class STF_EXPORT FloatField : public _Field<float>
{
public:
    FloatField(Model *model);
    using _Field<float>::operator=;
};

class STF_EXPORT DateTimeField : public _Field<Time>
{
public:
    DateTimeField(Model *model);
    using _Field<Time>::operator=;
};

}}

#endif // NUMERICFIELDS_HPP
