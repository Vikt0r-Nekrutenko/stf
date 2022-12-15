#include "imodel.hpp"

stf::smv::IView* stf::smv::BaseModel::update(stf::smv::IView* sender, const float)
{
  return sender;
}

stf::smv::IView* stf::smv::BaseModel::keyEventsHandler(stf::smv::IView* sender, const int)
{
  return sender;
}

stf::smv::IView* stf::smv::BaseModel::mouseEventsHandler(stf::smv::IView* sender, const MouseRecord&)
{
  return sender;
}
