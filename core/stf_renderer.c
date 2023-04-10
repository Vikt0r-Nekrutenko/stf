#include "stf_renderer.h"
#include "stf_utils.h"

#ifndef WIN_SYS
#include <sys/ioctl.h>
#include <err.h>
#include <fcntl.h>
#include <unistd.h>
#endif

#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdio.h>

#ifndef WIN_SYS
char cellRec[] = "\33[39;40m.";
int cellRecSize = sizeof(cellRec);
#endif

static STF_Renderer mRenderer;

void setCursorVisibility(char visibility)
{
#ifdef WIN_SYS
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = visibility;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
#else
    if(visibility)
        system("stty echo");
    printf("\33[?25%c\33[?1000%c", (!visibility ? 'l' : 'h'), (!visibility ? 'h' : 'l'));
#endif
}

void  STF_RendererCreate()
{
#ifdef WIN_SYS
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    mRenderer.mWidth = csbi.srWindow.Right + 1;
    mRenderer.mHeight = csbi.srWindow.Bottom + 1;

    mRenderer.mArray = (pixel_t*)calloc((mRenderer.mWidth * mRenderer.mHeight), sizeof(CHAR_INFO));
#else
    struct winsize ws;
    int fd;

    fd = open("/dev/tty", O_RDWR);
    if(fd < 0) err(1, "/dev/tty");
    if(ioctl(fd,TIOCGWINSZ, &ws) < 0) err(1, "/dev/tty");
    close(fd);

    mRenderer.mWidth = ws.ws_col;
    mRenderer.mHeight = ws.ws_row;

    mRenderer.mArray = (pixel_t*)calloc(mRenderer.mWidth * mRenderer.mHeight, sizeof(pixel_t));
#endif
    setCursorVisibility(0);
}

void  STF_RendererDestroy()
{
    setCursorVisibility(1);
    free(mRenderer.mArray);
}

void  STF_RendererDisplay()
{
#ifdef WIN_SYS
    COORD       pos  = { (SHORT)mRenderer.mWidth,(SHORT)mRenderer.mHeight};
    COORD       zero = { 0,0 };
    SMALL_RECT  rect = { 0,0, (SHORT)mRenderer.mWidth, (SHORT)mRenderer.mHeight};
    WriteConsoleOutput(GetStdHandle(STD_OUTPUT_HANDLE), mRenderer.mArray, pos, zero, &rect);
#else
    for(int y = 0; y < mRenderer.mHeight; ++y) {
        for(int x = 0; x < mRenderer.mWidth; ++x) {
            pixel_t *pix = &mRenderer.mArray[mRenderer.mWidth * y + x];
            printf("\33[%d;%dH\33[3%c;40m%c", y + 1, x + 1, pix->mColor, pix->mSymbol);
    	}
    }
#endif
}

void  STF_RendererClear(const char sym)
{
    const int l = mRenderer.mWidth * mRenderer.mHeight;

#ifdef WIN_SYS
    for(int i = 0; i < l; ++i) {
        mRenderer.mArray[i].Attributes      = STF_Default;
        mRenderer.mArray[i].Char.AsciiChar  = sym;
    }
#else
    for(int i = 0; i < l; ++i) {
        mRenderer.mArray[i].mSymbol = sym;
        mRenderer.mArray[i].mColor  = '0' + STF_Default;
    }
#endif
}

void  STF_RendererDrawPixel(const int x, const int y, const char sym)
{
    if(x < 0 || y < 0 || x >= mRenderer.mWidth || y >= mRenderer.mHeight)
        return;
#ifdef WIN_SYS
    mRenderer.mArray[mRenderer.mWidth * y + x].Char.AsciiChar = sym;
#else
    mRenderer.mArray[mRenderer.mWidth * y + x].mSymbol = sym;
#endif
}

void  STF_RendererDrawColoredPixel(const int x, const int y, const char sym, const unsigned char col)
{
    if(x < 0 || y < 0 || x >= mRenderer.mWidth || y >= mRenderer.mHeight)
        return;
#ifdef WIN_SYS
    mRenderer.mArray[mRenderer.mWidth * y + x].Char.AsciiChar = sym;
    mRenderer.mArray[mRenderer.mWidth * y + x].Attributes = col;
#else
    mRenderer.mArray[mRenderer.mWidth * y + x].mSymbol  = sym;
    mRenderer.mArray[mRenderer.mWidth * y + x].mColor   = '0' + col;
#endif
}

int STF_RendererDrawMoney(const int x, const int y, const char *str, const unsigned char color)
{
    const int strN = strlen(str);
    int n = strN;
    int p = 0;
    const char *ptr = str;
    while(*ptr != 0) {
        if(n % 3 == 0 && n != strN && *(ptr-1) != '-')
            STF_RendererDrawPixel(x + p++, y, ' ');
        STF_RendererDrawColoredPixel(x + p++, y, *ptr++, color);
        n--;
    }
    return p;
}

void  STF_RendererDrawText(const int x, const int y, const char *str)
{
    int n = 0;
    const char *ptr = str;
    while(*ptr != 0) {
        STF_RendererDrawPixel(x + n++, y, *ptr++);
    }
}

void STF_RendererDrawColoredText(const int x, const int y, const char *str, const unsigned char color)
{
    int n = 0;
    const char *ptr = str;
    while(*ptr != 0) {
        STF_RendererDrawColoredPixel(x + n++, y, *ptr++, color);
    }
}

void  STF_RendererDrawInt(const int x, const int y, const int n)
{
    char buffer[STR_BUFF_SIZE];
    STF_itoa(n, buffer);
    STF_RendererDrawText(x, y, buffer);
}

void  STF_RendererDrawFloat(const int x, const int y, const float n)
{
    char buffer[STR_BUFF_SIZE];
    STF_ftoa(n, buffer);
    STF_RendererDrawText(x, y, buffer);
}

void  STF_RendererDraw(const int x, const int y, const char *format, ...)
{
    va_list vl;
    va_start(vl, format);

    int it = 0;
    unsigned char color = STF_Default;
    for (const char *ptr = format; *ptr != '\0'; ptr++)
    {
        if (*ptr == '%')
        {
            ptr++;
            if (*ptr == 's')
            {
                const char *str = va_arg(vl, const char *);
                STF_RendererDrawColoredText(x + it, y, str, color);
                it += (int)strlen(str);
            }
            else if(*ptr == 'm')
            {
                int n = va_arg(vl, int);
                char buff[STR_BUFF_SIZE];
                STF_itoa(n, buff);
                unsigned char color = STF_Default;
                if(n > 0)
                    color = STF_Green;
                else if(n < 0)
                    color = STF_Red;
                STF_RendererDrawMoney(x + it, y, buff, color);
                it += (int)strlen(buff) + (strlen(buff) % 3) - 1;
            }
            else if(*ptr == 'd')
            {
                int n = va_arg(vl, int);
                char buff[STR_BUFF_SIZE];
                STF_itoa(n, buff);
                STF_RendererDrawColoredText(x + it, y, buff, color);
                it += (int)strlen(buff);
            }
            else if(*ptr == 'f')
            {
                double n = va_arg(vl, double);
                char buff[STR_BUFF_SIZE];
                STF_ftoa((float)n, buff);
                STF_RendererDrawColoredText(x + it, y, buff, color);
                it += (int)strlen(buff);
            }
            else if(*ptr == 'c')
            {
                char sym = (char)va_arg(vl, int);
                STF_RendererDrawColoredPixel(x + it++, y, sym, color);
            }
            else if(*ptr == 'C')
            {
                char tmpColor = *ptr++;
                switch (tmpColor) {
                case '0': color = STF_Black; break;
                case 'R': color = STF_Red; break;
                case 'G': color = STF_Green; break;
                case 'Y': color = STF_Yellow; break;
                case 'B': color = STF_Blue; break;
                case 'M': color = STF_Magenta; break;
                case 'C': color = STF_Cyan; break;
                case 'W': color = STF_White; break;
                default:  color = STF_Default; break;
                }
            }
        }
        else
        {
            STF_RendererDrawColoredPixel(x + it, y, *ptr, color);
            it++;
        }
    }
    va_end(vl);
}

void STF_RendererDrawSprite(const STF_Sprite *sprite, const int x, const int y)
{
    for(int py = 0; py < sprite->mHeight; ++py)
        for(int px = 0; px < sprite->mWidth; ++px)
            STF_RendererDrawPixel(px + x, py + y, sprite->mPixels[sprite->mWidth * py + px]);
}

void STF_RendererDrawClippedSprite(const STF_Sprite *sprite, const int px, const int py, const int x1, const int y1, const int x2, const int y2)
{
    for(int dy = y1; (int)dy < y2 && dy < sprite->mHeight; ++dy)
        for(int dx = x1; (int)dx < x2 && dx < sprite->mWidth; ++dx)
            STF_RendererDrawPixel(dx + px, dy + py, sprite->mPixels[sprite->mWidth * dy + dx]);
}

int STF_GetRendererWidth()
{
    return mRenderer.mWidth;
}

int STF_GetRendererHeight()
{
    return mRenderer.mHeight;
}

