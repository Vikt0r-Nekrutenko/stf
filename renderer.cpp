#include "renderer.hpp"
#include "utils.hpp"
#include <cstdarg>
#include <cstring>

stf::Renderer::Renderer()
  : Size(getws())
{

}

stf::Renderer::Renderer(const Vec2f& size)
  : Size(size)
{
  m_pixs = std::vector<uint8_t>(size.x * size.y);
}

void stf::Renderer::display()
{
  printf("\033[0;0H");
  for(uint8_t pix : m_pixs)
  {
    printf("%c", pix);
  }
}
    
void stf::Renderer::clear(const char sym)
{
  for(uint8_t y = 0; y < Size.y; y++)
  {
    for(uint8_t x = 0; x < Size.x; x++)
    {
      if(x==0 || y==0 || x==(uint8_t)Size.x-1 || y==(uint8_t)Size.y-1)
      {
        drawPixel({x, y}, '*');
      }
      else 
      {
        drawPixel({x, y}, sym);
      }
    }
  }
}

void stf::Renderer::drawPixel(const Vec2f& pos, const char sym)
{
  if(pos.x < 0.f || pos.y < 0.f || pos.x >= Size.x || pos.y >= Size.y) return;
  m_pixs.at(Size.x * (int)pos.y + (int)pos.x) = sym;
}

void stf::Renderer::drawText(const Vec2f& pos, const char *txt)
{
  int len = strlen(txt);
  for(int i = 0; i < len; i++)
  {
    drawPixel({pos.x + i, pos.y}, txt[i]);
  }
}

void stf::Renderer::drawNumber(const Vec2f& pos, const int n)
{
  char buff[str_buff_size];
  drawText(pos, tostr(n, buff));
}

void stf::Renderer::drawNumber(const Vec2f& pos, const double n)
{
  char buff[str_buff_size];
  drawText(pos, tostr(n, buff));
}

void stf::Renderer::draw(const Vec2f& pos, const char *format, ...)
{
  {
  va_list vl;
  va_start(vl, format);
  
  uint16_t it = 0;
  for (const char *ptr = format; *ptr != '\0'; ptr++)
  {
    if (*ptr == '%')
    {
      ptr++;
      if (*ptr == 's') 
      {
        const char *str = va_arg(vl, const char *);
        drawText({pos.x + it, pos.y}, str);
        it += strlen(str);
      }
      else if(*ptr == 'd')
      {
        int n = va_arg(vl, int);
        char buff[str_buff_size];
        drawText({pos.x+it, pos.y}, tostr(n, buff));
        it += strlen(buff);
      }
      else if(*ptr == 'f')
      {
        double n = va_arg(vl, double);
        char buff[str_buff_size];
        drawText({pos.x+it, pos.y}, tostr(n, buff));
        it += strlen(buff);
      }
    }
    else
    {
      drawPixel({pos.x+it, pos.y}, *ptr);
      it++;
    }
  }
  va_end(vl);
}
}

void stf::Renderer::drawLine(Vec2f p1, Vec2f p2, uint8_t sym)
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
