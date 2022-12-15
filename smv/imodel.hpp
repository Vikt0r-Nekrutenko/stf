#ifndef IMODEL_H
#define IMODEL_H

#include "global.hpp"

namespace stf { namespace smv {

class IView;

class STF_EXPORT BaseModel
{
public:
  virtual ~BaseModel() = default;

  virtual IView* update(IView* sender, const float dt);

  virtual IView* keyEventsHandler(IView* sender, const int key);

  virtual IView* mouseEventsHandler(IView* sender, const MouseRecord& mr);
};

}}
#endif // IMODEL_H
