#ifndef BOX_HPP
#define BOX_HPP

#include "vec2d.hpp"
#include "renderer.hpp"

namespace stf { namespace smv {

class STF_EXPORT Box
{
public:
    const Vec2d Size;
    const Vec2d Pos;

    Box(const Vec2d size, const Vec2d pos);

    virtual void show(Renderer &renderer)
    {
        for(int y = 0; y < Size.y; ++y) {
            for(int x = 0; x < Size.x; ++x) {
                renderer.drawPixel(Pos + Vec2d{x,y}, '#');
            }
        }
    }
};

}}
#endif // BOX_HPP
