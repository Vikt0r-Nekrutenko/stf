#include "renderer.hpp"
#include "utils.hpp"
#include <cstdarg>
#include <cstring>
#include <string>

stf::Logger stf::Renderer::log = stf::Logger();

stf::Renderer::Renderer(const Vec2d &size)
    : IRenderer(size)
{
#ifdef WIN_SYS
    m_pixs = std::vector<CHAR_INFO>(size.x * size.y);
#else
    std::string cellRec = "\033[30;40m#";
    m_pixs = std::vector<uint8_t>(size.x * size.y * cellRec.length());
    
    std::string::iterator it = cellRec.begin();
    for(auto &i : m_pixs) {
      if(*it == '\0') {
        it = cellRec.begin();
      } 
      i = *it++; 
    }
#endif
}

void stf::Renderer::display()
{
#ifdef WIN_SYS
    SMALL_RECT rect = {0,0, (SHORT)Size.x, (SHORT)Size.y};
    WriteConsoleOutput(GetStdHandle(STD_OUTPUT_HANDLE), m_pixs.data(), {(SHORT)Size.x,(SHORT)Size.y}, {0,0}, &rect);
#else
    printf("\033[H");
    fwrite(m_pixs.data(), m_pixs.size(), 1, stdout);
#endif
}

void stf::Renderer::clear(const char sym)
{
#ifdef WIN_SYS
    for(auto& p : m_pixs) {
        p.Attributes = 7;
        p.Char.AsciiChar = sym;
    }
#else
    uint32_t pcol = 3, psym = 8;
    for(uint32_t i = 0; i < Size.x*Size.y; ++i) {
      m_pixs.at(pcol + (i*9)) = '0';
      m_pixs.at(psym + (i*9)) = sym;
    }
    //memset(m_pixs.data(), sym, m_pixs.size());
#endif
}

void stf::Renderer::drawPixel(const Vec2d &pos, const char sym, const ColorTable& col)
{
#ifdef WIN_SYS
    if(pos.x < 0 || pos.y < 0 || pos.x >= Size.x || pos.y >= Size.y) return;
    m_pixs.at(Size.x * pos.y + pos.x).Char.AsciiChar = sym;
    m_pixs.at(Size.x * pos.y + pos.x).Attributes = WORD(col);
#else
    if(pos.x < 0 || pos.y < 0 || pos.x >= Size.x || pos.y >= Size.y) return;
    m_pixs.at((Size.x * pos.y + pos.x)*9 + 3) = char('0'+(uint8_t)col);
    m_pixs.at((Size.x * pos.y + pos.x)*9 + 8) = sym;
#endif
}

stf::IRenderer::IRenderer(const Vec2d &size)
    : Size(size) { }

void stf::IRenderer::drawText(const Vec2d& pos, const char *txt)
{
  int len = strlen(txt);
  for(int i = 0; i < len; i++)
  {
    drawPixel({pos.x + i, pos.y}, txt[i]);
  }
}

void stf::IRenderer::drawNumber(const Vec2d& pos, const int n)
{
  char buff[32]; stf::tostr(n, buff);
  drawText(pos, buff);
}

void stf::IRenderer::drawNumber(const Vec2d& pos, const double n)
{
  char buff[32]; stf::tostr(n, buff);
  drawText(pos, buff);
}

void stf::IRenderer::draw(const Vec2d& pos, const char *format, ...)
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
      else if(*ptr == 'c')
      {
        char sym = (char)va_arg(vl, int);
        drawPixel({pos.x+it++, pos.y}, sym);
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

void stf::IRenderer::drawLine(Vec2d p1, Vec2d p2, uint8_t sym)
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

void stf::IRenderer::drawFrame(const Vec2d &pos, const Vec2d &size)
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
