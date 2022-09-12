#include "basepausedgameview.hpp"


stf::smv::BasePausedGameView::BasePausedGameView(BaseModel *model)
    : BaseGameView(model)
{}

stf::smv::IView* stf::smv::BasePausedGameView::update(const float dt)
{
    return this;
}

stf::smv::IView* stf::smv::BasePausedGameView::keyEventsHandler(const int key)
{
    return m_model->keyEventsHandler(key);
}
