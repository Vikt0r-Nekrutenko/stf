#include "box.hpp"

stf::smv::Box::Box(const Vec2d size, const Vec2d pos)
    : Size(size), Pos(pos)
{
    m_box = new uint8_t[size.x * size.y];

    for(int y = 0; y < Size.y; ++y) {
        for(int x = 0; x < Size.x; ++x) {
            if(!x || !y || x==Size.x-1 || y==Size.y-1) {
                m_box[Size.x * y + x] = '*';
            }
        }
    }
}

stf::smv::Box::~Box()
{
    delete [] m_box;
}

void stf::smv::Box::show(Renderer &renderer)
{

}
