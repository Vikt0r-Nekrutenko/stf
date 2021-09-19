#pragma once
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>

#include "vec2d.hpp"
#include "input.hpp"
#include "global.hpp"

#ifndef WIN_SYS
#include <sys/ioctl.h>
#endif

namespace stf {

constexpr long long str_buff_size = 32;

Vec2d STF_EXPORT getws();
char * STF_EXPORT tostr(int n, char* b);
char * STF_EXPORT tostr(double n, char *b);

#ifndef WIN_SYS
void STF_EXPORT set_mode(int want_key);
int STF_EXPORT get_key();
#endif

InputRecord STF_EXPORT get_input();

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
