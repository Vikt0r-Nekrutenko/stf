#include "time.hpp"

stf::Time::Time(time_t *t)
{
    auto raw = time(t);
    auto now = std::localtime(&raw);

    m_year = now->tm_year;
    m_month = now->tm_mon;
    m_day = now->tm_mday;
    m_hours = now->tm_hour;
    m_minutes = now->tm_min;
    m_seconds = now->tm_sec;

    m_year += 1900;
    m_month += 1;
}

stf::Time::Time(uint32_t year, uint32_t month, uint32_t day, uint32_t hours, uint32_t minutes, uint32_t seconds)
    : m_year(year), m_month(month), m_day(day), m_hours(hours), m_minutes(minutes), m_seconds(seconds)
{
}

time_t stf::Time::asRaw() const
{
    uint64_t rawdt = 0;
    uint64_t sec = m_seconds;                 rawdt |= sec;
    uint64_t min = m_minutes;   min <<= 0x08; rawdt |= min;
    uint64_t hor = m_hours;     hor <<= 0x10; rawdt |= hor;
    uint64_t day = m_day;       day <<= 0x18; rawdt |= day;
    uint64_t mon = m_month;     mon <<= 0x20; rawdt |= mon;
    uint64_t yer = m_year;      yer <<= 0x28; rawdt |= yer;

    return rawdt;
}

stf::Time &stf::Time::getTimeFromClock(const clock_t &clock)
{
    m_hours = (time_t)(clock / 3'600'000);
    m_minutes = (clock / 60'000) % 60;
    m_seconds = (clock / 1000) % 60;
    return *this;
}

std::string stf::Time::dateAsString() const {
    return std::string(std::to_string(m_year) + "-" +
                       twoDigitsConvert(m_month) + "-" +
                       twoDigitsConvert(m_day));
}

std::string stf::Time::timeAsString() const {
    return std::string(twoDigitsConvert(m_hours) + ":" +
                       twoDigitsConvert(m_minutes) + ":" +
                       twoDigitsConvert(m_seconds));
}

std::string stf::Time::asString() const {
    return dateAsString() + " " + timeAsString();
}

bool stf::Time::operator ==(const stf::Time &t) const
{
    return asRaw() == t.asRaw();
}

bool stf::Time::operator !=(const Time &t) const
{
    return asRaw() != t.asRaw();
}

bool stf::Time::operator >(const Time &t) const
{
    return asRaw() > t.asRaw();
}

bool stf::Time::operator <(const Time &t) const
{
    return asRaw() < t.asRaw();
}

bool stf::Time::operator >=(const Time &t) const
{
    return asRaw() >= t.asRaw();
}

bool stf::Time::operator <=(const Time &t) const
{
    return asRaw() <= t.asRaw();
}

std::string stf::Time::twoDigitsConvert(int value) const {
    return (value < 10 ? "0" + std::to_string(value) : std::to_string(value));
}
