#include "renderer.hpp"
#include "utils.hpp"
#include <cstdarg>
#include <cstring>

stf::Renderer::Renderer()
  : Size(getws())
{
  #ifndef WIN_SYS

  m_pixs = std::vector<uint8_t>(Size.x * Size.y);
  
  #else

  m_pixs = new CHAR_INFO[Size.x * Size.y];

  for(int i = 0; i < Size.x * Size.y; ++i)
  {
    m_pixs[i].Attributes = 7;
    m_pixs[i].Char.AsciiChar = ' ';
  }

  #endif
}

stf::Renderer::Renderer(const Vec2d& size)
  : Size(size)
{
  #ifndef WIN_SYS

  m_pixs = std::vector<uint8_t>(size.x * size.y);
  
  #else

  m_pixs = new CHAR_INFO[size.x * size.y];
  
  for(int i = 0; i < size.x * size.y; ++i)
  {
    m_pixs[i].Attributes = 7;
    m_pixs[i].Char.AsciiChar = ' ';
  }

  #endif
}

void stf::Renderer::display()
{
  #ifndef WIN_SYS

  printf("\033[0;0H");
  /*for(uint8_t pix : m_pixs)
  {
    printf("%c", pix);
  }*/
  fwrite(m_pixs.data(), m_pixs.size(), 1, stdout);

  #else

  SMALL_RECT frame = { 0, 0, short(Size.x), short(Size.y) };
  SetConsoleCursorPosition( GetStdHandle(STD_OUTPUT_HANDLE), { 0,0 });
  WriteConsoleOutputA( GetStdHandle(STD_OUTPUT_HANDLE), m_pixs, { short(Size.x), short(Size.y) }, {0,0}, &frame);

  #endif
}
    
void stf::Renderer::clear(const char sym)
{
  for(int y = 0; y < Size.y; y++)
  {
    for(int x = 0; x < Size.x; x++)
    {
        drawPixel({x, y}, sym);
    }
  }
}

void stf::Renderer::drawPixel(const Vec2d& pos, const char sym)
{
  if(pos.x < 0 || pos.y < 0 || pos.x >= Size.x || pos.y >= Size.y) return;
  
  #ifndef WIN_SYS 
  
  m_pixs.at(Size.x * pos.y + pos.x) = sym;
  
  #else 

  m_pixs[Size.x * pos.y + pos.x].Char.AsciiChar = sym;

  #endif
}

void stf::Renderer::drawText(const Vec2d& pos, const char *txt)
{
  int len = strlen(txt);
  for(int i = 0; i < len; i++)
  {
    drawPixel({pos.x + i, pos.y}, txt[i]);
  }
}

void stf::Renderer::drawNumber(const Vec2d& pos, const int n)
{
  char buff[str_buff_size];
  drawText(pos, tostr(n, buff));
}

void stf::Renderer::drawNumber(const Vec2d& pos, const double n)
{
  char buff[str_buff_size];
  drawText(pos, tostr(n, buff));
}

void stf::Renderer::draw(const Vec2d& pos, const char *format, ...)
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
