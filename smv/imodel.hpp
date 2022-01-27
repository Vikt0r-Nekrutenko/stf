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

class STF_EXPORT BaseModel
{
public:
    virtual ~BaseModel() = default;

    virtual ModelBaseState update(const float dt) = 0;

    virtual ModelBaseState keyEventsHandler(const int key);

    virtual ModelBaseState mouseEventsHandler(const MouseRecord& mr);

    virtual void reset() = 0;

    ModelBaseState changeActiveState();

    inline ModelBaseState isActive()
    {
        return state;
    }

protected:

    ModelBaseState state = ModelBaseState::start;
};

}}
#endif // IMODEL_H
