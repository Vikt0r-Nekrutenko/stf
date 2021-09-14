#pragma once
#include <cstdint>
#include <sys/ioctl.h>
#include <limits>
#include <numeric>
#include <random>
#include "vec2f.hpp"

namespace stf {

constexpr long long str_buff_size = 32;

enum class InputType : uint8_t
{
    none    = 0,
    keyboard= 1,
    mouse   = 2,
};

enum class MouseInputType
{
    leftPressed     = 32,
    wheelPressed    = 33,
    rightPressed    = 34,
    buttonReleased  = 35,
    wheelUp         = 96,
    wheelDown       = 97,
};

struct MouseRecord
{
    int             unused;
    MouseInputType  type;
    int             x;
    int             y;
};

struct Input
{
    InputType type;
    union
    {
        int          keyRecord;
        MouseRecord  mouseRecord;
    };
};

Vec2f getws();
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
