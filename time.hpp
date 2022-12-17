#ifndef TIME_HPP
#define TIME_HPP

#include "global.hpp"
#include <ctime>
#include <cstdint>
#include <string>

namespace stf {

class STF_EXPORT Time
{
public:
    Time(time_t *t);

    Time(uint32_t year = 0, uint32_t month = 0, uint32_t day = 0, uint32_t hours = 0, uint32_t minutes = 0, uint32_t seconds = 0);

    time_t asRaw() const;

    Time& getTimeFromClock(const clock_t &clock);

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
#endif // TIME_HPP
