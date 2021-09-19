#pragma once

#include <cstdint>

namespace stf
{
enum class InputType : uint8_t
{
    none    = 0,
    keyboard= 1,
    mouse   = 2,
};

enum class MouseInputType
{
    leftPressed     = 32,
    wheelPressed    = 33,
    rightPressed    = 34,
    buttonReleased  = 35,
    wheelUp         = 96,
    wheelDown       = 97,
};

typedef struct _MouseRecord
{
    int             unused;
    MouseInputType  type;
    int             x;
    int             y;
} MouseRecord;

typedef struct _InputRecord
{
    InputType type;
    union
    {
        int          keyRecord;
        MouseRecord  mouseRecord;
    };
} InputRecord;
}
