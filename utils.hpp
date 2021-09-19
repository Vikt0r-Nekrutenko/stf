#pragma once
#include <cstdint>
#include <sys/ioctl.h>
#include <limits>
#include <numeric>
#include <random>
#include "vec2d.hpp"
#include "input.hpp"

namespace stf {

constexpr long long str_buff_size = 32;

Vec2d getws();
char *tostr(int n, char* b);
char *tostr(double n, char *b);
void set_mode(int want_key);
int get_key();
Input get_input();

template<typename t = double> t trand(const t min, const t max)
{
  assert(std::is_arithmetic<t>::value);
  assert(min < max);
  static std::random_device rd;
  static std::default_random_engine eng(rd());
  
  t value;
  if(std::numeric_limits<t>::is_integer)
  {
    std::uniform_int_distribution<t> distr(min, max);
    value = distr(eng);
  }
  else
  {
    std::uniform_real_distribution<t> distr(min, max);
    value = distr(eng);
  }
  return value;
}

}
