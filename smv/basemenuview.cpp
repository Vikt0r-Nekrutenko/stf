#include "basemenuview.hpp"
#include "basegameview.hpp"


stf::smv::BaseMenuView::BaseMenuView(BaseModel *model)
    : IView(model)
{}

stf::smv::IView* stf::smv::BaseMenuView::update(const float dt)
{
    return this;
}

stf::smv::IView* stf::smv::BaseMenuView::keyEventsHandler(const int key)
{
    if(key == 's') {
        return new BaseGameView(model);
    } else if (key == 'x') {
        return nullptr;
    }
    return this;
}

void stf::smv::BaseMenuView::show(Renderer &renderer)
{
    renderer.drawText({1, 1}, "This is Menu View. Press s to start, x to exit.");
}
