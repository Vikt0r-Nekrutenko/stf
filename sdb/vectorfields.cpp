#include "vectorfields.hpp"
#include "vec2f.hpp"

stf::sdb::Vec2dField::Vec2dField(Model *model)
    : _Field<Vec2d>()
{
    m_ptr = (Vec2d *)model->alloc({FieldID::INTF, 2}).allocate(sizeof(Vec2d));
}

stf::sdb::Vec2fField::Vec2fField(Model *model)
    : _Field<Vec2f>()
{
    m_ptr = (Vec2f *)model->alloc({FieldID::FLOATF, 2}).allocate(sizeof(Vec2f));
}

stf::sdb::IntVecField::IntVecField(Model *model, const uint32_t size) : _VecField(model, size) {}

stf::sdb::IntVecField::IntVecField(Model *model, const std::vector<int> &v) : _VecField(model, v) {}

stf::sdb::FloatVecField::FloatVecField(Model *model, const uint32_t size) : _VecField(model, size) {}

stf::sdb::FloatVecField::FloatVecField(Model *model, const std::vector<float> &v) : _VecField(model, v) {}

stf::sdb::Vec2dVectorField::Vec2dVectorField(Model *model, const uint32_t size) : _VecField(model, size) {}

stf::sdb::Vec2dVectorField::Vec2dVectorField(Model *model, const std::vector<Vec2d> &v) : _VecField(model, v) {}

stf::sdb::Vec2fVectorField::Vec2fVectorField(Model *model, const uint32_t size) : _VecField(model, size) {}

stf::sdb::Vec2fVectorField::Vec2fVectorField(Model *model, const std::vector<Vec2f> &v) : _VecField(model, v) {}
