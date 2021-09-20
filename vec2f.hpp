#pragma once

#include <cmath>

#include "global.hpp"

namespace stf
{

struct Vec2d;

struct STF_EXPORT Vec2f
{
  float x;
  float y;
  
  Vec2f(const float& x, const float& y);
  
  /*vec2f*/
  Vec2f operator+(const Vec2f& vec) const;
  
  Vec2f operator-(const Vec2f& vec) const;
  
  Vec2f operator*(const Vec2f& vec) const;
  
  Vec2f operator/(const Vec2f& vec) const;
  
  /*vec2d*/
  Vec2f operator+(const Vec2d& vec) const;
  
  Vec2f operator-(const Vec2d& vec) const;
  
  Vec2f operator*(const Vec2d& vec) const;
  
  Vec2f operator/(const Vec2d& vec) const;

  /*float*/
  Vec2f operator*(const float& n) const;
  
  Vec2f operator/(const float& n) const;
  
  Vec2f operator+(const float& n) const;

  Vec2f operator-(const float& n) const;
  
  Vec2f operator-() const;
  
  Vec2f& operator+=(const Vec2f& vec);
  
  Vec2f& operator-=(const Vec2f& vec);
  
  float diff(const Vec2f& vec) const;
  
  bool operator==(const Vec2f& vec) const;
  
  bool operator!=(const Vec2f& vec) const;
};

}
