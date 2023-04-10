#pragma once
#include <cstdint>
#include <vector>
#include "logger.hpp"
#include "sprite.hpp"
#include "vec2d.hpp"
#include "core/stf_renderer.h"

namespace stf {

enum class ColorTable : uint8_t
{
  Black     = STF_Black,
  Red	    = STF_Red,
  Green     = STF_Green,
  Yellow    = STF_Yellow,
  Blue      = STF_Blue,
  Magenta	= STF_Magenta,
  Cyan      = STF_Cyan,
  White     = STF_White,
  Default	= STF_Default
};
        
class STF_EXPORT Renderer
{
public:

    static Logger log;
    Vec2d Size { 0, 0 };

    Renderer();
    ~Renderer();

    virtual void display();
    virtual void clear(const char sym = ' ');
    virtual void drawPixel(const Vec2d& pos, const char sym, const ColorTable& col = ColorTable::Default);

    void drawText(const Vec2d& pos, const char *txt);
    void drawText(const Vec2d& pos, const char *txt, const ColorTable color);
    void drawNumber(const Vec2d& pos, const int n);
    void drawNumber(const Vec2d& pos, const float n);
    int draw(const Vec2d& pos, const char *format, ...);
    void drawLine(Vec2d p1, Vec2d p2, uint8_t sym);
    void drawFrame(const Vec2d& pos, const Vec2d& size);
    void drawSprite(const Sprite& sprite, bool isOnCenter = false, Vec2d pos = {0,0}, const stf::Vec2d& offset = {0,0});
    void drawAnimatedSprite(const AnimSpriteFromBMP24& sprite, bool isOnCenter = false, Vec2d pos = {0,0}, const stf::Vec2d& offset = {0,0});
};

}
