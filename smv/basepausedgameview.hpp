#ifndef BASEPAUSEDGAMEVIEW_HPP
#define BASEPAUSEDGAMEVIEW_HPP

#include "basegameview.hpp"

namespace stf { namespace smv {
class STF_EXPORT BasePausedGameView : public BaseGameView
{
public:
    BasePausedGameView(stf::smv::BaseModel *model);

    stf::smv::IView* update(const float dt) override;

    stf::smv::IView* keyEventsHandler(const int key) override;
};

}}

#endif // BASEPAUSEDGAMEVIEW_HPP
