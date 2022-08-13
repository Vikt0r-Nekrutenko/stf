#pragma once
#include <cstdint>
#include <ctime>
#include <string>

#include "vec2d.hpp"
#include "input.hpp"
#include "global.hpp"
#include "time.hpp"

#ifndef WIN_SYS
#include <sys/ioctl.h>
#endif

namespace stf {

constexpr long long str_buff_size = 32;

Vec2d STF_EXPORT getws();
char * STF_EXPORT tostr(int n, char* b);
char * STF_EXPORT tostr(double n, char *b);

#ifndef WIN_SYS
//void STF_EXPORT set_mode(int want_key);
//int STF_EXPORT get_key();
#endif

InputRecord STF_EXPORT get_input();

}
