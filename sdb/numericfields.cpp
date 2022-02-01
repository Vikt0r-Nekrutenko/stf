#include "numericfields.hpp"

stf::sdb::DateTimeField::DateTimeField(Model *model) : _Field<Time>()
{
    m_ptr = (Time *)model->alloc({FieldID::TIMEF, 1}).allocate(sizeof (Time));
}

stf::sdb::FloatField::FloatField(Model *model) : _Field<float>()
{
    m_ptr = (float *)model->alloc({FieldID::FLOATF, 1}).allocate(sizeof (float));
}

stf::sdb::IntField::IntField(Model *model) : _Field<int>()
{
    m_ptr = (int *)model->alloc({FieldID::INTF, 1}).allocate(sizeof (int));
}
