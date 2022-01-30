#include "basemenuview.hpp"


stf::smv::BaseMenuView::BaseMenuView(BaseModel *model)
    : BaseView(model)
{}

stf::smv::ModelBaseState stf::smv::BaseMenuView::update(const float dt)
{
    return stf::smv::ModelBaseState::none;
}

stf::smv::ModelBaseState stf::smv::BaseMenuView::keyEventsHandler(const int key)
{
    if(key == 's') {
        return stf::smv::ModelBaseState::start;
    } else if (key == 'x') {
        return stf::smv::ModelBaseState::exit;
    }
    return stf::smv::ModelBaseState::none;
}

void stf::smv::BaseMenuView::show(Renderer &renderer)
{
    renderer.drawText({1, 1}, "This is Menu View. Press s to start, x to exit.");
}
