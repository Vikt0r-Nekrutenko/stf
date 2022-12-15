#include "stf_renderer.h"

static STF_Renderer mRenderer;

void  STF_RendererCreate()
{

}

void  STF_RendererDestroy()
{

}

void  STF_RendererDisplay()
{

}

void  STF_RendererClear(const pixel_t sym)
{

}

void  STF_RendererDrawPixel(const int x, const int y, const pixel_t sym){}
void  STF_RendererDrawColoredPixel(const int x, const int y, const pixel_t sym, const pixel_t col){}
void  STF_RendererDrawText(const int x, const int y, const char *str){}
void  STF_RendererDrawInt(const int x, const int y, const int n){}
void  STF_RendererDrawFloat(const int x, const int y, const float n){}
void  STF_RendererDraw(const int x, const int y, const char *format, ...){}
