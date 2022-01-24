#ifndef BOX_HPP
#define BOX_HPP

#include "vec2d.hpp"
#include "renderer.hpp"
#include "functional"
#include "input.hpp"

namespace stf { namespace smv {

class STF_EXPORT Box
{
public:
    const Vec2d Size;
    const Vec2d Pos;
    const std::function<void(const MouseRecord& mr)> onClickHandler;

    Box(const Vec2d size, const Vec2d pos);

    virtual void show(Renderer &renderer);
    bool isOverlapped(const Vec2d& pos);
};

}}
#endif // BOX_HPP
