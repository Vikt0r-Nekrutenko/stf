#ifndef IMODEL_H
#define IMODEL_H

#include "global.hpp"
#include "vec2f.hpp"
#include "vec2d.hpp"
#include "input.hpp"

namespace stf { namespace smv {

enum class ModelBaseState : uint8_t
{
    none,
    start,
    pause,
    end,
    exit,
};

class STF_EXPORT IModel
{
public:
    IModel(const stf::Vec2d bords);

    virtual ModelBaseState update(const float dt)
    {
        pos += vel * dt;

        if(pos.x < 0 || pos.x >= bords.x) vel.x = -vel.x;
        if(pos.y < 0 || pos.y >= bords.y) vel.y = -vel.y;

        return ModelBaseState::none;
    }

    stf::Vec2f pos = { 3, 3 }, vel { -30, -30 };
    stf::Vec2d bords;

    virtual ModelBaseState keyEventsHandler(const int key)
    {
        if (key == 'p')
            return ModelBaseState::pause;
        else if(key == 'x')
            return ModelBaseState::end;
        return ModelBaseState::none;
    }

    virtual ModelBaseState mouseEventsHandler(const MouseRecord& mr)
    {
        return ModelBaseState::none;
    }

    bool setActiveState()
    {
        return isOnPaused ^= -1;
    }

protected:

    int isOnPaused = false;
};

}}
#endif // IMODEL_H
