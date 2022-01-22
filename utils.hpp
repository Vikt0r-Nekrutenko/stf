#pragma once
#include <cstdint>
#include <ctime>
#include <string>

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

class STF_EXPORT Time
{
public:
    Time(time_t *t);

    Time(uint32_t year = 0, uint32_t month = 0, uint32_t day = 0, uint32_t hours = 0, uint32_t minutes = 0, uint32_t seconds = 0);

    time_t asRaw() const;

    std::string dateAsString() const;

    std::string timeAsString() const;

    std::string asString() const;

    bool operator == (const Time& t) const;

    bool operator != (const Time& t) const;

    bool operator > (const Time& t) const;

    bool operator < (const Time& t) const;

    bool operator >= (const Time& t) const;

    bool operator <= (const Time& t) const;
private:
    uint32_t m_year, m_month, m_day, m_hours, m_minutes, m_seconds;

    inline std::string twoDigitsConvert(int value) const;
};

}
