#pragma once
#include <cstdint>
#include <vector>
#include "vec2d.hpp"

namespace stf {
    
class Renderer
{
  public:

  const Vec2d<uint8_t> Size;
  
  Renderer(const Vec2d<uint8_t>& size);
  
  void display();
  void clear(const char sym = ' ');
  
  void drawPixel(const Vec2d<uint8_t>& pos, const char sym);
  void drawText(const Vec2d<uint8_t>& pos, const char *txt);
  void drawNumber(const Vec2d<uint8_t>& pos, const int n);
  void drawNumber(const Vec2d<uint8_t>& pos, const double n);
  void draw(const Vec2d<uint8_t>& pos, const char *format, ...);
  
  private:
  
  std::vector<uint8_t> m_pixs;
};
}