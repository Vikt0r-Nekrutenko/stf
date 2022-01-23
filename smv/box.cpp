#include "box.hpp"

stf::smv::Box::Box(const Vec2d size, const Vec2d pos)
    : Size(size), Pos(pos)
{

}

void stf::smv::Box::show(Renderer &renderer)
{
    renderer.drawFrame(Pos, Size, '*');
}
