#ifndef RANDOM_HPP
#define RANDOM_HPP

#include <random>
#include "global.hpp"
#include "vec2d.hpp"
#include "vec2f.hpp"

namespace stf {

class STF_EXPORT Random
{
public:
    Random(const int seed = 0xffff);
    float getNum(const float min, const float max);
    int getNum(const int min, const int max);
    stf::Vec2d getVecD(const Vec2d& limX, const Vec2d& limY);
    stf::Vec2f getVecF(const Vec2f& limX, const Vec2f& limY);
private:
    static std::random_device rd;
    static std::default_random_engine eng;
};
}
#endif // RANDOM_HPP
