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
    virtual ~Box();

    virtual void show(Renderer &renderer);

protected:
    uint8_t *m_box;
};

}}
#endif // BOX_HPP
