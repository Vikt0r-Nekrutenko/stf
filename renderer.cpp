#include "renderer.hpp"
#include <cstdarg>
#include <cstring>
#include "core/stf_utils.h"

stf::Logger stf::Renderer::log = stf::Logger();

void stf::Renderer::display()
{
    STF_RendererDisplay();
}

void stf::Renderer::clear(const char sym)
{
    STF_RendererClear(sym);
}

void stf::Renderer::drawPixel(const Vec2d &pos, const char sym, const ColorTable& col)
{
    STF_RendererDrawColoredPixel(pos.x, pos.y, sym, (unsigned char)col);
}

stf::Renderer::Renderer()
{
    STF_RendererCreate();
    Size = { STF_GetRendererWidth(), STF_GetRendererHeight() };
}

stf::Renderer::~Renderer()
{
    STF_RendererDestroy();
}

void stf::Renderer::drawText(const Vec2d& pos, const char *txt)
{
    STF_RendererDrawText(pos.x, pos.y, txt);
}

void stf::Renderer::drawText(const Vec2d& pos, const char *txt, const ColorTable color)
{
    STF_RendererDrawColoredText(pos.x, pos.y, txt, (unsigned char)color);
}

void stf::Renderer::drawNumber(const Vec2d& pos, const int n)
{
    STF_RendererDrawInt(pos.x, pos.y, n);
}

void stf::Renderer::drawNumber(const Vec2d& pos, const float n)
{
    STF_RendererDrawFloat(pos.x, pos.y, n);
}

int stf::Renderer::draw(const Vec2d& pos, const char *format, ...)
{
    va_list vl;
    va_start(vl, format);

    uint16_t it = 0;
    ColorTable color = ColorTable::Default;
    for (const char *ptr = format; *ptr != '\0'; ptr++)
    {
        if (*ptr == '%')
        {
            ptr++;
            if (*ptr == 's')
            {
                const char *str = va_arg(vl, const char *);
                drawText({pos.x + it, pos.y}, str, color);
                it += strlen(str);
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
                int writtenSymbols = STF_RendererDrawMoney(pos.x + it, pos.y, buff, color);
                it += writtenSymbols;
            }
            else if(*ptr == 'd')
            {
                int n = va_arg(vl, int);
                char buff[STR_BUFF_SIZE];
                STF_itoa(n, buff);
                drawText({pos.x + it, pos.y}, buff, color);
                it += strlen(buff);
            }
            else if(*ptr == 'f')
            {
                double n = va_arg(vl, double);
                char buff[STR_BUFF_SIZE];
                STF_ftoa(n, buff);
                drawText({pos.x + it, pos.y}, buff, color);
                it += strlen(buff);
            }
            else if(*ptr == 'c')
            {
                char sym = (char)va_arg(vl, int);
                drawPixel({pos.x + it++, pos.y}, sym, color);
            }
            else if(*ptr == 'C')
            {
                char tmpColor = *ptr++;
                switch (tmpColor) {
                case '0': color = ColorTable::Black; break;
                case 'R': color = ColorTable::Red; break;
                case 'G': color = ColorTable::Green; break;
                case 'Y': color = ColorTable::Yellow; break;
                case 'B': color = ColorTable::Blue; break;
                case 'M': color = ColorTable::Magenta; break;
                case 'C': color = ColorTable::Cyan; break;
                case 'W': color = ColorTable::White; break;
                default:  color = ColorTable::Default; break;
                }
            }
        }
        else
        {
            drawPixel({pos.x + it, pos.y}, *ptr, color);
            it++;
        }
    }
    va_end(vl);
    return pos.x + it;
}

void stf::Renderer::drawLine(Vec2d p1, Vec2d p2, uint8_t sym)
{
  int steep = std::abs(p2.y - p1.y) > std::abs(p2.x - p1.x);
  if (steep)
  {
    std::swap(p1.x, p1.y);
    std::swap(p2.x, p2.y);
  }
  if (p1.x > p2.x)
  {
    std::swap(p1.x, p2.x);
    std::swap(p1.y, p2.y);
  }
  int dx = p2.x - p1.x;
  int dy = std::abs(p2.y - p1.y);
  int error = dx >> 1;
  int ystep = (p1.y < p2.y) ? 1 : -1;
  int y = p1.y;
  for (int x = p1.x; x <= p2.x; x++)
  {
    drawPixel({steep ? y : x, steep ? x : y}, sym);
    error -= dy;
    if (error < 0)
    {
      y += ystep;
      error += dx;
    }
  }
}

void stf::Renderer::drawFrame(const Vec2d &pos, const Vec2d &size)
{
    for(int y = pos.y; y < pos.y + size.y; ++y) {
        for(int x = pos.x; x < pos.x + size.x; ++x) {
            if(x==pos.x || x==size.x+pos.x-1) {
                drawPixel({x,y}, '|');
            } else if(y==pos.y || y==size.y+pos.y-1) {
                drawPixel({x,y}, '-');
            }
        }
    }

    drawPixel({pos.x, pos.y}, '+');
    drawPixel({pos.x + size.x - 1, pos.y}, '+');
    drawPixel({pos.x, pos.y + size.y - 1}, '+');
    drawPixel({pos.x + size.x - 1, pos.y + size.y - 1}, '+');
}

void stf::Renderer::drawSprite(const Sprite &sprite, bool isOnCenter, Vec2d pos, const Vec2d &offset)
{
    if(isOnCenter && pos == Vec2d{0,0}) {
        pos += Size / 2 - sprite.size() / 2 + offset;
    }
    STF_RendererDrawSprite(&sprite.sprite(), pos.x, pos.y);
}

void stf::Renderer::drawAnimatedSprite(const AnimSpriteFromBMP24 &sprite, bool isOnCenter, Vec2d pos, const Vec2d &offset)
{
    if(isOnCenter && pos == Vec2d{0,0}) {
        pos += Size / 2 - Vec2d{(int)sprite.clipWidth(), sprite.size().y} / 2 + offset;
    }
    int x1 = sprite.currentFrame() * sprite.clipWidth();
    int y1 = 0;

    int x2 = sprite.currentFrame() * sprite.clipWidth() + sprite.clipWidth();
    int y2 = sprite.size().y;

    STF_RendererDrawClippedSprite(&sprite.sprite(), pos.x - x1, pos.y, x1,y1, x2,y2);
}
