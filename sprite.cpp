#include "sprite.hpp"

void Sprite::readParams(std::ifstream &file)
{
    file >> m_size.x >> m_size.y;
}
