#include "random.hpp"

float stf::Random::getNum(const float min, const float max)
{
    std::uniform_real_distribution<float> distr(min, max);
    return distr(eng);
}

int stf::Random::getNum(const int min, const int max)
{
    std::uniform_int_distribution<int> distr(min, max);
    return distr(eng);
}

stf::Vec2d stf::Random::getVecD(const Vec2d &limX, const Vec2d &limY)
{
    std::uniform_int_distribution<int> distrX(limX.x, limX.y);
    std::uniform_int_distribution<int> distrY(limY.x, limY.y);
    return Vec2d(distrX(eng), distrY(eng));
}

stf::Vec2f stf::Random::getVecF(const Vec2f& limX, const Vec2f& limY)
{
    std::uniform_real_distribution<float> distrX(limX.x, limX.y);
    std::uniform_real_distribution<float> distrY(limY.x, limY.y);
    return Vec2f(distrX(eng), distrY(eng));
}

void stf::Random::setSeed(const uint32_t seed)
{
    eng.seed(seed);
}
