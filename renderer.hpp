#pragma once
#include <cstdint>
#include <vector>
#include "vec2f.hpp"

namespace stf {
    
class Renderer
{
  public:

  const Vec2f Size;
  
  Renderer();
  Renderer(const Vec2f& size);
  
  void display();
  void clear(const char sym = ' ');
  
  void drawPixel(const Vec2f& pos, const char sym);
  void drawText(const Vec2f& pos, const char *txt);
  void drawNumber(const Vec2f& pos, const int n);
  void drawNumber(const Vec2f& pos, const double n);
  void draw(const Vec2f& pos, const char *format, ...);
  void drawLine(Vec2f p1, Vec2f p2, uint8_t sym);
  
  private:
  
  std::vector<uint8_t> m_pixs;
};
}