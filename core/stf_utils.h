#ifndef STF_UTILS_H
#define STF_UTILS_H

#include "global.hpp"

#ifdef __cplusplus
extern "C" {
#endif

#define STR_BUFF_SIZE 32

#define STF_INPUTTYPE_NONE     0
#define STF_INPUTTYPE_KEYBOARD 1
#define STF_INPUTTYPE_MOUSE    2

#define STF_MOUSE_EVENT_leftPressed      32
#define STF_MOUSE_EVENT_wheelPressed     33
#define STF_MOUSE_EVENT_rightPressed     34
#define STF_MOUSE_EVENT_buttonReleased   35
#define STF_MOUSE_EVENT_wheelUp          96
#define STF_MOUSE_EVENT_wheelDown        97

typedef struct {
    int stfInputType;
    union
    {
        int key;
        struct
        {
            int stfMouseEvent;
            int cursorX;
            int cursorY;
        };
    };
} STF_InputRecord;

void STF_EXPORT STF_itoa(int n, char *b);
void STF_EXPORT STF_ftoa(float n, char *b);
void STF_EXPORT STF_PollInput(STF_InputRecord *input);
float STF_EXPORT STF_Delay(const int framesPerSecond);
double STF_EXPORT STF_GetDeltaTime();

#ifdef __cplusplus
}
#endif

#endif // STF_UTILS_H
