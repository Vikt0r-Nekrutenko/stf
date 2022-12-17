#pragma once

#include <cmath>
#include "global.hpp"

namespace stf
{

struct Vec2f;

struct STF_EXPORT Vec2d
{
  int x;
  int y;
  
  Vec2d(const int& x, const int& y);
  
  /*vec2d*/
  Vec2d operator+(const Vec2d& vec) const;
  
  Vec2d operator-(const Vec2d& vec) const;
  
  Vec2d operator*(const Vec2d& vec) const;
  
  Vec2d operator/(const Vec2d& vec) const;
  
  /*vec2f*/
  Vec2d operator+(const Vec2f& vec) const;
  
  Vec2d operator-(const Vec2f& vec) const;
  
  Vec2d operator*(const Vec2f& vec) const;
  
  Vec2d operator/(const Vec2f& vec) const;

  /*int*/

  Vec2d operator*(const int& n) const;
  
  Vec2d operator/(const int& n) const;
  
  Vec2d operator+(const int& n) const;

  Vec2d operator-(const int& n) const;
  
  Vec2d operator-() const;
  
  Vec2d& operator+=(const Vec2d& vec);
  
  Vec2d& operator-=(const Vec2d& vec);
  
  float diff(const Vec2d& vec) const;
  
  bool operator==(const Vec2d& vec) const;
  
  bool operator!=(const Vec2d& vec) const;
};

}
