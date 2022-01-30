#ifndef BOX_HPP
#define BOX_HPP

#include "vec2d.hpp"
#include "renderer.hpp"
#include "event.hpp"
#include <string>

namespace stf { namespace smv {

class STF_EXPORT Box
{
public:
    Event onClickHandler;
    std::string caption;
    const Vec2d Size;
    const Vec2d Pos;

    Box(const Vec2d size, const Vec2d pos, const std::string& caption, TMouseEventHandler meh);
    virtual ~Box() = default;

    virtual void show(Renderer &renderer);
    bool isOverlapped(const Vec2d& pos);
};

}}
#endif // BOX_HPP
