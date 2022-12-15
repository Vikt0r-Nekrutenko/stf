#include "stf_renderer.h"

static STF_Renderer mRenderer;

void  STF_RendererCreate()
{
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    mRenderer.mWidth = csbi.srWindow.Right + 1;
    mRenderer.mHeight = csbi.srWindow.Bottom + 1;

    mRenderer.mArray = (pixel_t*)calloc((mRenderer.mWidth * mRenderer.mHeight), sizeof(CHAR_INFO));

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = 0;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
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
