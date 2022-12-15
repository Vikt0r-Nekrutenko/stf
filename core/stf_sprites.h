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

void STF_EXPORT STF_SpriteDestroy(STF_Sprite *sprite);
void STF_EXPORT STF_SpriteSaveAsText(STF_Sprite *sprite, const char *fileName);
STF_Sprite STF_EXPORT STF_SpriteLoad(const char *fileName);
STF_Sprite STF_EXPORT STF_SpriteLoadFromBMP24(const char *fileName);
STF_Sprite STF_EXPORT STF_SpriteLoadFromBMP24WB(const char *fileName);

#ifdef __cplusplus
}
#endif

#endif // STF_SPRITES_H
