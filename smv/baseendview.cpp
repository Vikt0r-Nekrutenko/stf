#include "baseendview.hpp"

stf::smv::BaseEndView::BaseEndView(BaseModel *model)
    : BaseView(model)
{}

stf::smv::ModelBaseState stf::smv::BaseEndView::update(const float dt)
{
    return stf::smv::ModelBaseState::none;
}

stf::smv::ModelBaseState stf::smv::BaseEndView::keyEventsHandler(const int key)
{
    return stf::smv::ModelBaseState::menu;
}

void stf::smv::BaseEndView::show(Renderer &renderer)
{
    renderer.drawText({1, 1}, "This is End View. Press eny key to exit.");
}
