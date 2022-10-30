#pragma once
#include <cstdint>
#include <vector>
#include "vec2f.hpp"
#include "vec2d.hpp"

#ifdef WIN_SYS
#include <windows.h>
#endif

namespace stf {
    
class STF_EXPORT IRenderer
{
public:
    const Vec2d Size;

    IRenderer(const Vec2d& size);

    virtual void display() = 0;
    virtual void clear(const char sym = ' ') = 0;
    virtual void drawPixel(const Vec2d& pos, const char sym, const uint8_t col = 7) = 0;

    void drawText(const Vec2d& pos, const char *txt);
    void drawNumber(const Vec2d& pos, const int n);
    void drawNumber(const Vec2d& pos, const double n);
    void draw(const Vec2d& pos, const char *format, ...);
    void drawLine(Vec2d p1, Vec2d p2, uint8_t sym);
    void drawFrame(const Vec2d& pos, const Vec2d& size);

};
#ifdef COLORED_RENDERER
class STF_EXPORT Renderer : public IRenderer
{
  public:
  
  Renderer(const Vec2d& size);
  
  void display() final;
  void clear(const char sym = ' ') final;
  void drawPixel(const Vec2d& pos, const char sym, const uint8_t col = 7) final;
  
  private:
  
  std::vector<uint8_t> m_pixs;
};
#else
class STF_EXPORT Renderer : public IRenderer
{
  public:

  Renderer(const Vec2d& size);

  void display() final;
  void clear(const char sym = ' ') final;
  void drawPixel(const Vec2d& pos, const char sym, const uint8_t col = 7) final;

  private:

#ifndef WIN_SYS
  std::vector<uint8_t> m_pixs;
#else
  std::vector<CHAR_INFO> m_pixs;
#endif
};
#endif
}
