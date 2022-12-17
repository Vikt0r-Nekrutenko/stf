#include "vec2d.hpp"
#include "vec2f.hpp"

using namespace stf;

Vec2d::Vec2d(const int& x, const int& y)
:
x(x),
y(y)
{

}

/*vec2d*/
Vec2d Vec2d::operator+(const Vec2d& vec) const
{
return { x + vec.x, y + vec.y };
}

Vec2d Vec2d::operator-(const Vec2d& vec) const
{
return { x - vec.x, y - vec.y };
}

Vec2d Vec2d::operator*(const Vec2d& vec) const
{
return { x * vec.x, y * vec.y };
}

Vec2d Vec2d::operator/(const Vec2d& vec) const
{
return { x / (vec.x == 0 ? 1 : vec.x), y / (vec.y == 0 ? 1 : vec.y) };
}

/*vec2f*/
Vec2d Vec2d::operator+(const Vec2f& vec) const
{
return { int(x + vec.x), int(y + vec.y) };
}

Vec2d Vec2d::operator-(const Vec2f& vec) const
{
return { int(x - vec.x), int(y - vec.y) };
}

Vec2d Vec2d::operator*(const Vec2f& vec) const
{
return { int(x * vec.x), int(y * vec.y) };
}

Vec2d Vec2d::operator/(const Vec2f& vec) const
{
return { int(x / vec.x), int(y / vec.y) };
}

/*int*/

Vec2d Vec2d::operator*(const int& n) const
{
return { x * n, y * n };
}

Vec2d Vec2d::operator/(const int& n) const
{
return { x / n, y / n };
}

Vec2d Vec2d::operator+(const int& n) const
{
return { x + n, y + n };
}

Vec2d Vec2d::operator-(const int& n) const
{
return { x - n, y - n };
}

Vec2d Vec2d::operator-() const
{
return { -x, -y };
}

Vec2d& Vec2d::operator+=(const Vec2d& vec)
{
x += vec.x;
y += vec.y;
return *this;
}

Vec2d& Vec2d::operator-=(const Vec2d& vec)
{
x -= vec.x;
y -= vec.y;
return *this;
}

float Vec2d::diff(const Vec2d& vec) const
{
return std::sqrt(std::pow(x-vec.x, 2) + std::pow(y-vec.y, 2));
}

bool Vec2d::operator==(const Vec2d& vec) const
{
return this->diff(vec) < 1;
}

bool Vec2d::operator!=(const Vec2d& vec) const
{
return this->diff(vec) > 1;
}
