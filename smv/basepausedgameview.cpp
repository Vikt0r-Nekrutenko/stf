#include "basepausedgameview.hpp"


stf::smv::BasePausedGameView::BasePausedGameView(BaseModel *model)
    : BaseGameView(model)
{}

stf::smv::ModelBaseState stf::smv::BasePausedGameView::update(const float dt)
{
    return stf::smv::ModelBaseState::pause;
}

stf::smv::ModelBaseState stf::smv::BasePausedGameView::keyEventsHandler(const int key)
{
    return m_model->keyEventsHandler(key);
}
