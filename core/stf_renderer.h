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

void STF_EXPORT STF_RendererCreate();
void STF_EXPORT STF_RendererDestroy();
void STF_EXPORT STF_RendererDisplay();
void STF_EXPORT STF_RendererClear(const pixel_t sym);

void STF_EXPORT STF_RendererDrawPixel(const int x, const int y, const pixel_t sym);
void STF_EXPORT STF_RendererDrawColoredPixel(const int x, const int y, const pixel_t sym, const pixel_t col);
void STF_EXPORT STF_RendererDrawText(const int x, const int y, const char *str);
void STF_EXPORT STF_RendererDrawInt(const int x, const int y, const int n);
void STF_EXPORT STF_RendererDrawFloat(const int x, const int y, const float n);
void STF_EXPORT STF_RendererDraw(const int x, const int y, const char *format, ...);

//void STF_EXPORT STF_RendererDrawSprite(STF_Renderer *renderer, const STF_Sprite *sprite, const int x, const int y);
//void STF_EXPORT STF_RendererDrawClippedSprite(STF_Renderer *renderer, const STF_Sprite *sprite, const int px, const int py, const int x1, const int y1, const int x2, const int y2);

#ifdef __cplusplus
}
#endif


#endif // STF_RENDERER_H
