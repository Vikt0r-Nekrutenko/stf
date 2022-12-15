#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <vector>
#include <list>
#include <string>
#include "vec2d.hpp"

namespace stf {

const char endl = '\n';

class STF_EXPORT Logger
{
public:
    Logger();

    const std::list<std::vector<std::string> > &stream() const;

    uint32_t x() const;
    void setX(uint32_t newX);

    uint32_t y() const;
    void setY(uint32_t newY);

    uint32_t height() const;
    void setHeight(uint32_t newHeight);

    Logger& operator << (const std::string& s);
    Logger& operator << (const int& s);
    Logger& operator << (const char& s);
    Logger& operator << (const double& s);
    Logger& operator << (const stf::Vec2d& s);

private:

    void pop();

    std::list<std::vector<std::string>> mStream;
    uint32_t mIndx = 0;
    uint32_t mX = 0, mY = 0;
    uint32_t mHeight = 3;
};
}
#endif // LOGGER_HPP
