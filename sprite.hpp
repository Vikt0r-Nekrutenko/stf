#ifndef SPRITE_HPP
#define SPRITE_HPP

#include <fstream>
#include "renderer.hpp"

namespace stf {

class STF_EXPORT Sprite
{
public:
    Sprite() = default;
    Sprite(const char *path);
    virtual ~Sprite();

    virtual void show(stf::Renderer &renderer, bool isOnCenter = false, Vec2d pos = {0,0}, const stf::Vec2d& offset = {0,0}) const;

    inline const stf::Vec2d& Size() const { return m_size; }
    inline const std::vector<stf::Vec2d>& markers() const { return m_markers; }

protected:
    
    std::vector<stf::Vec2d> m_markers;
    stf::Vec2d m_size = { 0, 0 };
    char *m_rect = nullptr;

    virtual void readParams(std::ifstream &file);
    virtual void readRect(std::ifstream &file);
};

class STF_EXPORT SpriteFromBMP : public Sprite
{
    SpriteFromBMP(const char *path) : Sprite(path) {}

    void readParams(std::ifstream &file) override
    {
        int off = 0;
        int bitCount = 0;

        file.seekg(0xa, std::ios_base::beg);
        file.read((char*)&off, 4);

        file.seekg(0x12, std::ios_base::cur);
        file.read((char*)&m_size.x, 4);
        file.read((char*)&m_size.y, 4);

        file.seekg(0x1c, std::ios_base::beg);
        file.read((char*)&bitCount, 2);
        if(bitCount != 24) throw;

        m_rect = new char[m_size.x * m_size.y + 1];
        memset(m_rect, '@', m_size.x * m_size.y + 1);

        file.seekg(off, std::ios_base::beg);
    }

    void readRect(std::ifstream &file) override
    {
        for(int y = m_size.y - 1; y >= 0; --y) {
            for(int x = 0; x < m_size.x; ++x) {
                uint32_t pixel;
                file.read((char*)&pixel, 3);
                m_rect[m_size.x * y + 1] = !pixel ? '#' : ',';
            }
            file.seekg(m_size.x % 4, std::ios_base::cur);
        }
    }
};

}

#endif // SPRITE_HPP
