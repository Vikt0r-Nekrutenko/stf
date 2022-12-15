#ifndef STF_RENDERER_H
#define STF_RENDERER_H

#include "global.hpp"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN_SYS
#include <windows.h>
#define pixel_t CHAR_INFO
#else
#define pixel_t unsigned char
#endif

typedef struct {
    pixel_t *mArray;
    int mWidth;
    int mHeight;
} STF_Renderer;

#ifdef __cplusplus
}
#endif


#endif // STF_RENDERER_H
