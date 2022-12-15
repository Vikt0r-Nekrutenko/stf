#ifndef STF_SPRITES_H
#define STF_SPRITES_H

#include "global.hpp"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int  mWidth;
    int  mHeight;
    char *mPixels;
} STF_Sprite;

#ifdef __cplusplus
}
#endif

#endif // STF_SPRITES_H
