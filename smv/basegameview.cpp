#include "basegameview.hpp"

stf::smv::BaseGameView::BaseGameView(BaseModel *model)
    : IView(model)
{}

stf::smv::IView* stf::smv::BaseGameView::update(const float dt)
{
    return m_model->update(dt);
}

stf::smv::IView* stf::smv::BaseGameView::keyEventsHandler(const int key)
{
    return m_model->keyEventsHandler(key);
}
