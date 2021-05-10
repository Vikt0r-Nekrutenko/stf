#pragma once
#include <cstdint>
#include <sys/ioctl.h>

namespace stf {

constexpr long long str_buff_size = 32;

winsize getws();
char *itostr(int n, char* b);
char *ftostr(const double n, char *buff, const uint8_t max_sym = 2u);
void set_mode(int want_key);
int get_key();

}