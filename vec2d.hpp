#pragma once

#include <cmath>
#include "global.hpp"

namespace stf
{

struct STF_EXPORT Vec2d
{
  int x;
  int y;
  
  Vec2d(const int& x, const int& y)
  :
  x(x),
  y(y)
  {
    
  }
  
  /*vec2d*/
  Vec2d operator+(const Vec2d& vec) const
  {
    return { x + vec.x, y + vec.y };
  }
  
  Vec2d operator-(const Vec2d& vec) const
  {
    return { x - vec.x, y - vec.y };
  }
  
  Vec2d operator*(const Vec2d& vec) const
  {
    return { x * vec.x, y * vec.y };
  }
  
  Vec2d operator/(const Vec2d& vec) const
  {
    return { x / vec.x, y / vec.y };
  }
  
  /*vec2f*/
  Vec2d operator+(const Vec2f& vec) const
  {
    return { x + vec.x, y + vec.y };
  }
  
  Vec2d operator-(const Vec2f& vec) const
  {
    return { x - vec.x, y - vec.y };
  }
  
  Vec2d operator*(const Vec2f& vec) const
  {
    return { x * vec.x, y * vec.y };
  }
  
  Vec2d operator/(const Vec2f& vec) const
  {
    return { x / vec.x, y / vec.y };
  }

  /*int*/

  Vec2d operator*(const int& n) const
  {
    return { x * n, y * n };
  }
  
  Vec2d operator/(const int& n) const
  {
    return { x / n, y / n };
  }
  
  Vec2d operator+(const int& n) const
  {
    return { x + n, y + n };
  }

  Vec2d operator-(const int& n) const
  {
    return { x - n, y - n };
  }
  
  Vec2d operator-() const
  {
    return { -x, -y };
  }
  
  Vec2d& operator+=(const Vec2d& vec)
  {
    x += vec.x;
    y += vec.y;
    return *this;
  }
  
  Vec2d& operator-=(const Vec2d& vec)
  {
    x -= vec.x;
    y -= vec.y;
    return *this;
  }
  
  float diff(const Vec2d& vec) const
  {
    return std::sqrt(std::pow(x-vec.x, 2) + std::pow(y-vec.y, 2));
  }
  
  bool operator==(const Vec2d& vec) const
  {
    return this->diff(vec) < 1;
  }
  
  bool operator!=(const Vec2d& vec) const
  {
    return this->diff(vec) > 1;
  }
};

}