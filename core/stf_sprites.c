#include "stf_sprites.h"
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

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

void loadBMP24(FILE *file, STF_Sprite *sprite, int *offToPixels)
{
    int bitCount = 0;
    fseek(file, 0xa, SEEK_SET);
    fread(offToPixels, 4, 1, file);

    fseek(file, 0x12, SEEK_SET);
    int w = 0, h = 0;
    fread(&w, 4, 1, file);
    fread(&h, 4, 1, file);

    fseek(file, 0x1c, SEEK_SET);
    fread(&bitCount, 2, 1, file);

    assert(bitCount == 24);

    if(sprite->mWidth != w && sprite->mHeight != h)
    {
        sprite->mWidth = w;
        sprite->mHeight = h;

        const int spriteLenght = sprite->mWidth * sprite->mHeight + 1;
        sprite->mPixels = (char*)calloc(spriteLenght, sizeof(char));
    }
    fseek(file, *offToPixels, SEEK_SET);
}

STF_Sprite  STF_SpriteLoadFromBMP24(const char *fileName)
{
    FILE *file = fopen(fileName, "rb");
    STF_Sprite sprite;

    int offToPixels = 0;
    loadBMP24(file, &sprite, &offToPixels);

    for(int y = sprite.mHeight - 1; y >= 0; --y) {
        for(int x = 0; x < sprite.mWidth; ++x) {
            int pixel = 0u;
            fread(&pixel, 3, 1, file);
            sprite.mPixels[sprite.mWidth * y + x] = pixel ? ' ' : '#';
        }
        fseek(file, sprite.mWidth % 4, SEEK_CUR);
    }
    fclose(file);
    return sprite;
}

//static const char AsciiShortGradient[] = "@%#*+=-:\"'`. ";
//static const uint32_t ShortGradienLength = sizeof AsciiShortGradient;
static const char AsciiGradient[] = "$@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/\\|()1{}[]?-_+~<>i!lI;:,\"^`'. ";
static const int GradientLength = sizeof AsciiGradient;
static const int PixPerGrad = 256 / GradientLength;

STF_Sprite  STF_SpriteLoadFromBMP24WB(const char *fileName)
{
    FILE *file = fopen(fileName, "rb");
    STF_Sprite sprite;

    int offToPixels = 0;
    loadBMP24(file, &sprite, &offToPixels);

    for(int y = sprite.mHeight - 1; y >= 0; --y) {
        for(int x = 0; x < sprite.mWidth; ++x) {
            unsigned char r = 0u, g = 0u, b = 0u;
            fread(&r, 1, 1, file);
            fread(&g, 1, 1, file);
            fread(&b, 1, 1, file);

            int averrgb = (r + g + b) / 3;
            const int indx = averrgb / PixPerGrad;

            if(indx < GradientLength) {
                sprite.mPixels[sprite.mWidth * y + x] = AsciiGradient[indx];
            } else
                sprite.mPixels[sprite.mWidth * y + x] = ' ';
        }
        fseek(file, sprite.mWidth % 4, SEEK_CUR);
    }
    fclose(file);
    return sprite;
}
