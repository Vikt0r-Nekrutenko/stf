#pragma once

#include <iostream>

namespace stf
{

template <class t = uint8_t>
struct Vec2d
{
  t x;
  t y;
  
  Vec2d(const t& x, const t& y)
  :
  x(x),
  y(y)
  {
    
  }
  
  Vec2d<t> operator+(const Vec2d<t>& vec)
  {
    return { x + vec.x, y + vec.y };
  }
  
  Vec2d<t> operator-(const Vec2d<t>& vec)
  {
    return { x - vec.x, y - vec.y };
  }
  
  Vec2d<t> operator*(const Vec2d<t>& vec)
  {
    return { x * vec.x, y * vec.y };
  }
  
  Vec2d<t> operator/(const Vec2d<t>& vec)
  {
    return { x / vec.x, y / vec.y };
  }
  
  Vec2d<t> operator-()
  {
    return { -x, -y };
  }
  
  Vec2d<t>& operator+=(const Vec2d<t>& vec)
  {
    x += vec.x;
    y += vec.y;
    return *this;
  }
  
  Vec2d<t>& operator-=(const Vec2d<t>& vec)
  {
    x -= vec.x;
    y -= vec.y;
    return *this;
  }
  
  t diff(const Vec2d<t>& vec)
  {
    return std::sqrt(std::pow(x-vec.x, 2) + std::pow(y-vec.y, 2));
  }
  
  bool operator==(const Vec2d<t>& vec)
  {
    return this->diff(vec) <= static_cast<t>(0.0001);
  }
  
  bool operator!=(const Vec2d<t>& vec)
  {
    return this->diff(vec) > static_cast<t>(0.0001);
  }
};

}