#ifndef SPRITE_HPP
#define SPRITE_HPP

#include <fstream>
#include "renderer.hpp"

class Sprite
{
public:
    Sprite() = default;
    Sprite(const char *path);
    ~Sprite();

    void show(stf::Renderer &renderer, const stf::Vec2d &pos) const;

    inline const stf::Vec2d& Size() const { return m_size; }

private:

    stf::Vec2d m_size = { 0, 0 };
    char *m_rect = nullptr;

    virtual void readParams(std::ifstream &file);
    virtual void readRect(std::ifstream &file);
};

#endif // SPRITE_HPP
