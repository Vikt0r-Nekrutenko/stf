#pragma once
#include <cstdint>
#include <vector>
#include "vec2f.hpp"
#include "vec2d.hpp"

#ifdef WIN_SYS
#include <windows.h>
#endif

namespace stf {
    
class STF_EXPORT Renderer
{
  public:

  const Vec2d Size;
  
  Renderer();
  Renderer(const Vec2d& size);
  
  void display();
  void clear(const char sym = ' ');
  
  void drawPixel(const Vec2d& pos, const char sym);
  void drawText(const Vec2d& pos, const char *txt);
  void drawNumber(const Vec2d& pos, const int n);
  void drawNumber(const Vec2d& pos, const double n);
  void draw(const Vec2d& pos, const char *format, ...);
  void drawLine(Vec2d p1, Vec2d p2, uint8_t sym);
  void drawFrame(const Vec2d& pos, const Vec2d& size);
  
  private:
  
  #ifndef WIN_SYS
  std::vector<uint8_t> m_pixs;
  #else
  CHAR_INFO *m_pixs = nullptr;
  #endif
};
}
