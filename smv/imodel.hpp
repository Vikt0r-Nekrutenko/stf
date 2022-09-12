#ifndef IMODEL_H
#define IMODEL_H

#include "global.hpp"
#include "input.hpp"

namespace stf { namespace smv {

class IView;

class STF_EXPORT BaseModel
{
public:
  virtual ~BaseModel() = default;

  virtual IView* update(const float dt) = 0;

  virtual IView* keyEventsHandler(const int key) = 0;

  virtual IView* mouseEventsHandler(const MouseRecord& mr) = 0;
};

}}
#endif // IMODEL_H
