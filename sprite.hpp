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
public:
    SpriteFromBMP() = default;
    SpriteFromBMP(const char *path);

protected:

    void readParams(std::ifstream &file) override;
    void readRect(std::ifstream &file) override;
};

class STF_EXPORT SpriteFromBMP24AsciiGrad : public SpriteFromBMP
{
public:
    SpriteFromBMP24AsciiGrad(const char *path);

protected:

    void readRect(std::ifstream &file);
};

}

#endif // SPRITE_HPP
