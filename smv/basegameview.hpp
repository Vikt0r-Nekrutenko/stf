#ifndef BASEGAMEVIEW_HPP
#define BASEGAMEVIEW_HPP

#include "iview.hpp"

namespace stf { namespace smv {

class STF_EXPORT BaseGameView : public BaseView
{
public:
    BaseGameView(BaseModel *model);

    IView* update(const float dt) override;

    IView* keyEventsHandler(const int key) override;
};

}}
#endif // BASEGAMEVIEW_HPP
