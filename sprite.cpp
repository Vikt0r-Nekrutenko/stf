#include "sprite.hpp"

void Sprite::readParams(std::ifstream &file)
{
    file >> m_size.x >> m_size.y;
}

void Sprite::readRect(std::ifstream &file)
{
    int length = m_size.x * m_size.y + 1;
    m_rect = new char[length];
    memset(m_rect, '@', length);

    file.getline(m_rect, length);
}
