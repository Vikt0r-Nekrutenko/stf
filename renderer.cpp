#include "renderer.hpp"
#include "utils.hpp"

stf::Renderer::Renderer(const uint8_t w, const uint8_t h)
    :
    Width(w),
    Height(h)
{
    m_pixs = std::vector<uint8_t>(w * h);
}

void stf::Renderer::display()
{
  printf("\033[0;0H");
  for(int y = 0; y < Height; y++)
  {
    for(int x = 0; x < Width; x++)
    {
      int i = Width * y + x;
      printf("%c", m_pixs.at(i));
    }
    if(y != Height-1) printf("\n");
  }
}
    
void stf::Renderer::clear(const char sym)
{
    for(int y = 0; y < Height; y++)
    {
        for(int x = 0; x < Width; x++)
        {
          if(x==0 || y==0 || x==Width-1 || y==Height-1)
          {
            drawPixel(x, y, '*');
          }
          else drawPixel(x, y, sym);
        }
    }
}

void stf::Renderer::drawPixel(const uint8_t x, const uint8_t y, const char sym)
{
    if(x >= Width || y >= Height) return;
    m_pixs.at(Width * y + x) = sym;
}

void stf::Renderer::drawText(const uint8_t x, const uint8_t y, const char *txt)
{
    int len = strlen(txt);
    for(int i = 0; i < len; i++)
    {
      drawPixel(x + i, y, txt[i]);
    }
}

void stf::Renderer::drawNumber(const uint8_t x, const uint8_t y, const int n)
{
    char buff[32];
    drawText(x, y, itostr(n, buff));
}

void stf::Renderer::drawNumber(const uint8_t x, const uint8_t y, const double n)
{
    char buff[32];
    drawText(x, y, ftostr(n, buff));
}