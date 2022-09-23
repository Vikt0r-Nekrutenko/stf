#include "animsprite.hpp"
#include <cstring>

stf::AnimSprite::AnimSprite(const char *path) : Sprite()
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

void stf::AnimSprite::show(stf::Renderer &renderer, bool isOnCenter, Vec2d pos, const Vec2d &offset) const
{
    if(isOnCenter && pos == Vec2d{0,0}) {
        pos += renderer.Size / 2 - m_size / 2 + offset;
    }
    for(int y = 0; y < m_size.y; ++y) {
        for(int x = 0; x < m_size.x; ++x) {

            int ox = x + m_size.x * m_curfrm;
            if(m_rect[m_realWidth * y + ox] != ',')
                renderer.drawPixel(stf::Vec2d(x,y) + pos, m_rect[m_realWidth * y + ox]);
        }
    }
}

void stf::AnimSprite::readParams(std::ifstream &file)
{
    file >> m_size.x >> m_size.y >> m_frames;
    m_realWidth = m_size.x * m_frames;
}

void stf::AnimSprite::readRect(std::ifstream &file)
{
    int length = m_realWidth * m_size.y + 1;
    m_rect = new char[length];
    memset(m_rect, '@', length);

    std::string line;
    std::getline(file, line); // drop the param line

    for(int y = 0; y < m_size.y; ++y) {
        std::getline(file, line);
        for(unsigned int x = 0; x < m_realWidth; ++x) {
            m_rect[m_realWidth * y + x] = line[x];
        }
    }
}
