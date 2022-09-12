#include "baseendview.hpp"

stf::smv::BaseEndView::BaseEndView(BaseModel *model)
    : BaseView(model)
{}

stf::smv::IView* stf::smv::BaseEndView::update(const float dt)
{
    return this;
}

stf::smv::IView* stf::smv::BaseEndView::keyEventsHandler(const int key)
{
    return this;
}

void stf::smv::BaseEndView::show(Renderer &renderer)
{
    renderer.drawText({1, 1}, "This is End View. Press eny key to exit.");
}
