#ifndef BASEGAMEVIEW_HPP
#define BASEGAMEVIEW_HPP

#include "baseview.hpp"

namespace stf { namespace smv {

class STF_EXPORT BaseGameView : public BaseView
{
public:
    BaseGameView(BaseModel *model);

    ModelBaseState update(const float dt) override;

    ModelBaseState keyEventsHandler(const int key) override;
};

}}
#endif // BASEGAMEVIEW_HPP
