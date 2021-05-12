#pragma once
#include <cstdint>
#include <vector>
#include "vec2d.hpp"

namespace stf {
    
class Renderer
{
  public:
  const uint8_t Width;
  const uint8_t Height;
  
  Renderer(const uint8_t w, const uint8_t h);
  void display();
  void clear(const char sym = ' ');
  
  void drawPixel(const uint8_t x, const uint8_t y, const char sym);
  void drawText(const uint8_t x, const uint8_t y, const char *txt);
  void drawNumber(const uint8_t x, const uint8_t y, const int n);
  void drawNumber(const uint8_t x, const uint8_t y, const double n);
  void draw(const uint8_t x, const uint8_t y, const char *format, ...);
  
  void drawPixel(const Vec2d<uint8_t>& pos, const char sym);
  void drawText(const Vec2d<uint8_t>& pos, const char *txt);
  void drawNumber(const Vec2d<uint8_t>& pos, const int n);
  void drawNumber(const Vec2d<uint8_t>& pos, const double n);
  void draw(const Vec2d<uint8_t>& pos, const char *format, ...);
  
  private:
  
  std::vector<uint8_t> m_pixs;
};
}