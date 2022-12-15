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

STF_Sprite  STF_SpriteLoad(const char *fileName)
{
    FILE *file = fopen(fileName, "r");
    STF_Sprite sprite;
    char buff[32];

    fgets(buff, sizeof(buff), file);
    sprite.mWidth = atoi(buff);

    fgets(buff, sizeof(buff), file);
    sprite.mHeight = atoi(buff);

    const int spriteLenght = sprite.mWidth * sprite.mHeight;
    sprite.mPixels = (char*)calloc(spriteLenght, sizeof(char));
    fread(sprite.mPixels, sizeof(char) * spriteLenght, 1, file);

    fclose(file);
    return sprite;
}

STF_Sprite  STF_SpriteLoadFromBMP24(const char *fileName){}
STF_Sprite  STF_SpriteLoadFromBMP24WB(const char *fileName){}
