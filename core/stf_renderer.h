#ifndef STF_RENDERER_H
#define STF_RENDERER_H

#include "stf_sprites.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN_SYS

#include <windows.h>
#define pixel_t CHAR_INFO

#define STF_Black     0
#define STF_Red	      12
#define STF_Green	  10
#define STF_Yellow    14
#define STF_Blue      9
#define STF_Magenta	  13
#define STF_Cyan      11
#define STF_White     15
#define STF_Default	  7

#else

typedef struct
{
    unsigned char mSymbol;
    unsigned char mColor;
} pixel_t;

#define STF_Black     0
#define STF_Red	      1
#define STF_Green     2
#define STF_Yellow    3
#define STF_Blue      4
#define STF_Magenta	  5
#define STF_Cyan      6
#define STF_White     7
#define STF_Default	  9

#endif

typedef struct {
    pixel_t *mArray;
    int mWidth;
    int mHeight;
} STF_Renderer;

int STF_EXPORT STF_GetRendererWidth();
int STF_EXPORT STF_GetRendererHeight();
void STF_EXPORT STF_RendererCreate();
void STF_EXPORT STF_RendererDestroy();
void STF_EXPORT STF_RendererDisplay();
void STF_EXPORT STF_RendererClear(const char sym);

void STF_EXPORT STF_RendererDrawPixel(const int x, const int y, const char sym);
void STF_EXPORT STF_RendererDrawColoredPixel(const int x, const int y, const char sym, const unsigned char col);
int STF_RendererDrawMoney(const int x, const int y, const char *str, const unsigned char color);
void STF_EXPORT STF_RendererDrawText(const int x, const int y, const char *str);
void STF_EXPORT STF_RendererDrawColoredText(const int x, const int y, const char *str, const unsigned char color);
void STF_EXPORT STF_RendererDrawInt(const int x, const int y, const int n);
void STF_EXPORT STF_RendererDrawFloat(const int x, const int y, const float n);
void STF_EXPORT STF_RendererDraw(const int x, const int y, const char *format, ...);

void STF_EXPORT STF_RendererDrawSprite(const STF_Sprite *sprite, const int x, const int y);
void STF_EXPORT STF_RendererDrawClippedSprite(const STF_Sprite *sprite, const int px, const int py, const int x1, const int y1, const int x2, const int y2);

#ifdef __cplusplus
}
#endif


#endif // STF_RENDERER_H
