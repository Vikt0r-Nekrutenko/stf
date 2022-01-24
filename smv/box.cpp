#include "box.hpp"

stf::smv::Box::Box(const Vec2d size, const Vec2d pos)
    : Size(size), Pos(pos)
{

}

void stf::smv::Box::show(Renderer &renderer)
{
    renderer.drawFrame(Pos, Size);
}

bool stf::smv::Box::isOverlapped(const Vec2d &pos)
{
    return pos.x >= Pos.x && pos.x < Pos.x + Size.x &&
            pos.y >= Pos.y && pos.y < Pos.y + Size.y;
}
