#include "imodel.hpp"

stf::smv::IView* stf::smv::BaseModel::update(stf::smv::IView* sender, const float dt)
{
  return sender;
}

stf::smv::IView* stf::smv::BaseModel::keyEventsHandler(stf::smv::IView* sender, const int key)
{
  return sender;
}

stf::smv::IView* stf::smv::BaseModel::mouseEventsHandler(stf::smv::IView* sender, const MouseRecord& mr)
{
  return sender;
}