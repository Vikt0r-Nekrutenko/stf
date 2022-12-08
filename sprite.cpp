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

stf::SpriteFromBMP::SpriteFromBMP(const char *path) : Sprite()
{
    std::ifstream file(path, std::ios_base::binary);

    if(file.is_open()) {
        readParams(file);

        if(m_size != stf::Vec2d(0,0)) {
            readRect(file);
        }
    }
    file.close();
}

void stf::SpriteFromBMP::readParams(std::ifstream &file)
{
    int off = 0;
    int bitCount = 0;

    file.seekg(0xa, std::ios_base::beg);
    file.read((char*)&off, 4);

    file.seekg(0x12, std::ios_base::beg);
    file.read((char*)&m_size.x, 4);
    file.read((char*)&m_size.y, 4);

    file.seekg(0x1c, std::ios_base::beg);
    file.read((char*)&bitCount, 2);
    if(bitCount != 24) throw;

    m_rect = new char[m_size.x * m_size.y + 1];
    memset(m_rect, '@', m_size.x * m_size.y + 1);

    file.seekg(off, std::ios_base::beg);
}

void stf::SpriteFromBMP::readRect(std::ifstream &file)
{
    for(int y = m_size.y - 1; y >= 0; --y) {
        std::vector<Vec2d>::iterator markerIt = m_markers.begin();
        for(int x = 0; x < m_size.x; ++x) {
            uint32_t pixel = 0u;
            file.read((char*)&pixel, 3);
            if(pixel == 0xff) {
                m_markers.insert(markerIt++, {x,y});
            }
            m_rect[m_size.x * y + x] = !pixel ? '#' : ',';
        }
        file.seekg(m_size.x % 4, std::ios_base::cur);
    }
}

//static const char AsciiShortGradient[] = "@%#*+=-:\"'`. ";
//static const uint32_t ShortGradienLength = sizeof AsciiShortGradient;
static const char AsciiGradient[] = "$@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/\\|()1{}[]?-_+~<>i!lI;:,\"^`'. ";
static const uint32_t GradientLength = sizeof AsciiGradient;
static const uint32_t PixPerGrad = 256 / GradientLength;

stf::SpriteFromBMP24AsciiGrad::SpriteFromBMP24AsciiGrad(const char *path) : SpriteFromBMP()
{
    std::ifstream file(path, std::ios_base::binary);

    if(file.is_open()) {
        readParams(file);

        if(m_size != stf::Vec2d(0,0)) {
            readRect(file);
        }
    }
    file.close();
}

void stf::SpriteFromBMP24AsciiGrad::readRect(std::ifstream &file)
{
    for(int y = m_size.y - 1; y >= 0; --y) {
        for(int x = 0; x < m_size.x; ++x) {
            uint8_t r = 0u, g = 0u, b = 0u;
            file.read((char *)&r, 1);
            file.read((char *)&g, 1);
            file.read((char *)&b, 1);

            uint8_t averrgb = (r + g + b) / 3;
            const uint32_t indx = averrgb / PixPerGrad;

            if(indx < GradientLength) {
                m_rect[m_size.x * y + x] = AsciiGradient[indx];
            } else
                m_rect[m_size.x * y + x] = ' ';
        }
        file.seekg(m_size.x % 4, std::ios_base::cur);
    }
}
