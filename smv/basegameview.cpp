#include "basegameview.hpp"

stf::smv::BaseGameView::BaseGameView(BaseModel *model)
    : BaseView(model)
{}

stf::smv::ModelBaseState stf::smv::BaseGameView::update(const float dt)
{
    return m_model->update(dt);
}

stf::smv::ModelBaseState stf::smv::BaseGameView::keyEventsHandler(const int key)
{
    return m_model->keyEventsHandler(key);
}
