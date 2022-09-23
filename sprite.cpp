#include "sprite.hpp"
#include <cstring>

stf::Sprite::Sprite(const char *path)
{
    std::ifstream file(path);

    if(file.is_open()) {
        readParams(file);

        if(m_size != stf::Vec2d(0,0)) {
            readRect(file);
        }
    }
    file.close();
}

stf::Sprite::~Sprite()
{
    delete [] m_rect;
}

void stf::Sprite::show(stf::Renderer &renderer, bool isOnCenter, stf::Vec2d pos, const Vec2d &offset) const
{
    if(isOnCenter && pos == Vec2d{0,0}) {
        pos += renderer.Size / 2 - m_size / 2 + offset;
    }
    for(int y = 0; y < m_size.y; ++y) {
        for(int x = 0; x < m_size.x; ++x) {
            renderer.drawPixel(stf::Vec2d(x,y) + pos,
                               m_rect[m_size.x * y + x] == ',' ? ' ' : m_rect[m_size.x * y + x]);
        }
    }
}

void stf::Sprite::readParams(std::ifstream &file)
{
    file >> m_size.x >> m_size.y;
}

void stf::Sprite::readRect(std::ifstream &file)
{
    int length = m_size.x * m_size.y + 1;
    m_rect = new char[length];
    memset(m_rect, '@', length);

    std::string line;
    std::getline(file, line); // drop the param line

    for(int y = 0; y < m_size.y; ++y) {
        std::getline(file, line);
        for(int x = 0; x < m_size.x; ++x) {
            if(line[x] == '&') {
                m_markers.push_back({x,y});
                m_rect[m_size.x * y + x] = ',';
            } else {
                m_rect[m_size.x * y + x] = line[x];
            }
        }
    }
}
