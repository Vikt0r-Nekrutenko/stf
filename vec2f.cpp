#include "vec2f.hpp"
#include "vec2d.hpp"

using namespace stf;

Vec2f::Vec2f(const float& x, const float& y)
  :
  x(x),
  y(y)
  {
    
  }
  
  /*vec2f*/
  Vec2f Vec2f::operator+(const Vec2f& vec) const
  {
    return { x + vec.x, y + vec.y };
  }
  
  Vec2f Vec2f::operator-(const Vec2f& vec) const
  {
    return { x - vec.x, y - vec.y };
  }
  
  Vec2f Vec2f::operator*(const Vec2f& vec) const
  {
    return { x * vec.x, y * vec.y };
  }
  
  Vec2f Vec2f::operator/(const Vec2f& vec) const
  {
    return { x / vec.x, y / vec.y };
  }
  
  /*vec2d*/
  Vec2f Vec2f::operator+(const Vec2d& vec) const
  {
    return { x + vec.x, y + vec.y };
  }
  
  Vec2f Vec2f::operator-(const Vec2d& vec) const
  {
    return { x - vec.x, y - vec.y };
  }
  
  Vec2f Vec2f::operator*(const Vec2d& vec) const
  {
    return { x * vec.x, y * vec.y };
  }
  
  Vec2f Vec2f::operator/(const Vec2d& vec) const
  {
    return { x / vec.x, y / vec.y };
  }

  /*float*/
  Vec2f Vec2f::operator*(const float& n) const
  {
    return { x * n, y * n };
  }
  
  Vec2f Vec2f::operator/(const float& n) const
  {
    return { x / n, y / n };
  }
  
  Vec2f Vec2f::operator+(const float& n) const
  {
    return { x + n, y + n };
  }

  Vec2f Vec2f::operator-(const float& n) const
  {
    return { x - n, y - n };
  }
  
  Vec2f Vec2f::operator-() const
  {
    return { -x, -y };
  }
  
  Vec2f& Vec2f::operator+=(const Vec2f& vec)
  {
    x += vec.x;
    y += vec.y;
    return *this;
  }
  
  Vec2f& Vec2f::operator-=(const Vec2f& vec)
  {
    x -= vec.x;
    y -= vec.y;
    return *this;
  }
  
  float Vec2f::diff(const Vec2f& vec) const
  {
    return std::sqrt(std::pow(x-vec.x, 2) + std::pow(y-vec.y, 2));
  }
  
  bool Vec2f::operator==(const Vec2f& vec) const
  {
    return this->diff(vec) <= 0.0001f;
  }
  
  bool Vec2f::operator!=(const Vec2f& vec) const
  {
    return this->diff(vec) > 0.0001f;
  }