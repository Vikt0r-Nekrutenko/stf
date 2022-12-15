#ifndef RANDOM_HPP
#define RANDOM_HPP

#include <random>
#include "vec2d.hpp"
#include "vec2f.hpp"

namespace stf {

class STF_EXPORT Random
{
public:
    float getNum(const float min, const float max);
    int getNum(const int min, const int max);
    stf::Vec2d getVecD(const Vec2d& limX, const Vec2d& limY);
    stf::Vec2f getVecF(const Vec2f& limX, const Vec2f& limY);
    void setSeed(const uint32_t seed);
private:
    std::random_device rd;
    std::default_random_engine eng = std::default_random_engine(rd());
};
}
#endif // RANDOM_HPP
