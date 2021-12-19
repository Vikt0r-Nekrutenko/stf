#ifndef RANDOM_HPP
#define RANDOM_HPP

#include <random>
#include "global.hpp"

namespace stf {

class STF_EXPORT Random
{
public:
    Random() = default;
    Random(const int seed);
    float getNum(const float min, const float max);
    int getNum(const int min, const int max);
private:
    static std::random_device rd;
    std::default_random_engine eng;
};
}
#endif // RANDOM_HPP
