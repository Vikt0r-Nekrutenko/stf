#include "logger.hpp"

using namespace stf;

Logger::Logger()
{
    mStream.push_back({std::to_string(mIndx++), "loggen init ok"});
}

const std::list<std::vector<std::string> > &Logger::stream() const
{
    return mStream;
}

uint32_t Logger::x() const
{
    return mX;
}

void Logger::setX(uint32_t newX)
{
    mX = newX;
}

uint32_t Logger::y() const
{
    return mY;
}

void Logger::setY(uint32_t newY)
{
    mY = newY;
}

Logger &Logger::operator <<(const std::string &s)
{
    mStream.back().push_back(s);
    return *this;
}

void Logger::pop()
{
    if(mStream.size() >= mHeight)
        mStream.pop_front();
    mStream.push_back({std::to_string(mIndx++).append(1,'|')});
}

uint32_t Logger::height() const
{
    return mHeight;
}

void Logger::setHeight(uint32_t newHeight)
{
    mHeight = newHeight;
}

Logger &Logger::operator <<(const int &s)
{
    mStream.back().push_back(std::to_string(s));
    return *this;
}

Logger &Logger::operator <<(const char &s)
{
    if(s == endl)
        pop();
    else
        mStream.back().push_back(std::string().append(1, s));
    return *this;
}

Logger &Logger::operator <<(const double &s)
{
    mStream.back().push_back(std::to_string(s));
    return *this;
}

Logger &Logger::operator <<(const stf::Vec2d &s)
{
    mStream.back().push_back(std::to_string(s.x) + ":" + std::to_string(s.y));
    return *this;
}
