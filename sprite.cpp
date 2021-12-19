#include "sprite.hpp"

void stf::Sprite::show(stf::Renderer &renderer, const stf::Vec2d &pos) const
{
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

    file.getline(m_rect, length);
}
