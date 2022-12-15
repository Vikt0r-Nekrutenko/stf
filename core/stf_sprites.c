#include "stf_sprites.h"
#include <stdlib.h>
#include <stdio.h>

void  STF_SpriteDestroy(STF_Sprite *sprite)
{
    free(sprite->mPixels);
}

void  STF_SpriteSaveAsText(STF_Sprite *sprite, const char *fileName)
{
    FILE *file = fopen(fileName, "wt");
    fwrite(sprite->mPixels, sprite->mWidth * sprite->mHeight, 1, file);
    fclose(file);
}

STF_Sprite  STF_SpriteLoad(const char *fileName){}
STF_Sprite  STF_SpriteLoadFromBMP24(const char *fileName){}
STF_Sprite  STF_SpriteLoadFromBMP24WB(const char *fileName){}
