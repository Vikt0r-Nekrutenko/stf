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
    menu,
    end,
    exit,
};

class STF_EXPORT IModel
{
public:
    virtual ~IModel() = default;

    virtual ModelBaseState update(const float dt) = 0;

    virtual ModelBaseState keyEventsHandler(const int key)
    {
        if (key == 'p') {
            return changeActiveState();
        } else if(key == 'x') {
            return ModelBaseState::end;
        }
        return ModelBaseState::none;
    }

    virtual ModelBaseState mouseEventsHandler(const MouseRecord& mr)
    {
        return ModelBaseState::none;
    }

    ModelBaseState changeActiveState()
    {
        return state = state == ModelBaseState::pause ?
                    ModelBaseState::start :
                    ModelBaseState::pause;
    }

    ModelBaseState isActive()
    {
        return state;
    }

protected:

    ModelBaseState state = ModelBaseState::pause;
};

}}
#endif // IMODEL_H
