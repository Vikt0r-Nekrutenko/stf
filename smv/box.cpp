#include "box.hpp"

stf::smv::Box::Box(const Vec2d size, const Vec2d pos, const std::string& cap, TMouseEventHandler meh)
    : onClickHandler(meh), caption(cap), Size(size), Pos(pos)
{

}

void stf::smv::Box::show(Renderer &renderer)
{
    renderer.drawFrame(Pos, Size);
    std::string capView(caption.begin(), caption.size() > (size_t)(Size.x - 2) ?
                                        caption.begin() + Size.x - 2 :
                                        caption.end());
    renderer.drawText(Pos + 1, capView.c_str());
}

bool stf::smv::Box::isOverlapped(const Vec2d &pos)
{
    return pos.x >= Pos.x && pos.x < Pos.x + Size.x &&
            pos.y >= Pos.y && pos.y < Pos.y + Size.y;
}
