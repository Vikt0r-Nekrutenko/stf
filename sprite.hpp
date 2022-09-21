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

    virtual void show(stf::Renderer &renderer, const stf::Vec2d &pos) const;

    inline const stf::Vec2d& Size() const { return m_size; }
    inline const std::vector<stf::Vec2d> markers() const { return m_markers; }

protected:
    
    std::vector<stf::Vec2d> m_markers;
    stf::Vec2d m_size = { 0, 0 };
    char *m_rect = nullptr;

    virtual void readParams(std::ifstream &file);
    virtual void readRect(std::ifstream &file);
    void findMarkers();
};

}

#endif // SPRITE_HPP
