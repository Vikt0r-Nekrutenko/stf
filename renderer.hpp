#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <list>
#include "vec2f.hpp"
#include "vec2d.hpp"

#ifdef WIN_SYS
#include <windows.h>
#endif

namespace stf {

enum class ColorTable : uint8_t
{
#ifdef WIN_SYS
  Black   = 0,
  Red	    = 12,
  Green	  = 10,
  Yellow  = 14,
  Blue    = 9,
  Magenta	= 13,
  Cyan    = 11,
  White   = 15,
  Default	= 7
#else
  Black   = 0,
  Red	    = 1,
  Green	  = 2,
  Yellow  = 3,
  Blue    = 4,
  Magenta	= 5,
  Cyan    = 6,
  White   = 7,
  Default	= 9
#endif
};
    
const char endl = '\n';
    
class STF_EXPORT IRenderer
{
public:
    const Vec2d Size;

    IRenderer(const Vec2d& size);
    virtual~IRenderer() = default;

    virtual void display() = 0;
    virtual void clear(const char sym = ' ') = 0;
    virtual void drawPixel(const Vec2d& pos, const char sym, const ColorTable& col = ColorTable::Default) = 0;

    void drawText(const Vec2d& pos, const char *txt);
    void drawNumber(const Vec2d& pos, const int n);
    void drawNumber(const Vec2d& pos, const double n);
    void draw(const Vec2d& pos, const char *format, ...);
    void drawLine(Vec2d p1, Vec2d p2, uint8_t sym);
    void drawFrame(const Vec2d& pos, const Vec2d& size);
};

class STF_EXPORT Renderer : public IRenderer
{
  public:
  

  class Log
  {
    public:
    
    const int Height = 3;
    
    Log()
    {
      mStream.push_back({mIndx++, {std::string("log init")}});
    }
    
    void pop()
    {
      if(mStream.size() > Height) {
        mStream.pop_front();
      }
      mStream.push_back({mIndx++, {}});
    }
    
    Log& operator <<(const char s)
    {
      if(s == stf::endl)
        pop();
      else
      {
        mStream.back().second.push_back("");
        mStream.back().second.back().append(1, s);
      }
      return *this;
    }
    
    Log& operator <<(const std::string& s)
    {
      mStream.back().second.push_back(s);
      return *this;
    }
    
    std::list<std::pair<uint32_t, std::vector<std::string>>>::iterator begin()
    {
      return mStream.begin();
    }
    
    std::list<std::pair<uint32_t, std::vector<std::string>>>::iterator end()
    {
      return mStream.end();
    }
    
    std::list<std::pair<uint32_t, std::vector<std::string>>> mStream;
    uint32_t mIndx = 0;
  };
  static Log log;

  Renderer(const Vec2d& size);

  void display() final;
  void clear(const char sym = ' ') final;
  void drawPixel(const Vec2d& pos, const char sym, const ColorTable& col = ColorTable::Default) final;

  private:

#ifndef WIN_SYS
  std::vector<uint8_t> m_pixs;
#else
  std::vector<CHAR_INFO> m_pixs;
#endif
};
}
