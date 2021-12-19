#include "random.hpp"
#include "renderer.hpp"

std::random_device stf::Random::rd;
std::default_random_engine stf::Random::eng(rd());

stf::Random::Random(const int seed)
{
//    eng.seed(seed);
}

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
