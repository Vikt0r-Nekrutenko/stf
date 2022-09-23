#ifndef ANIMSPRITE_HPP
#define ANIMSPRITE_HPP

#include "sprite.hpp"

namespace stf {

class STF_EXPORT AnimSprite : public Sprite
{
public:
    AnimSprite(const char *path);
    ~AnimSprite() override = default;

    void show(stf::Renderer &renderer, bool isOnCenter = false, stf::Vec2d pos = {0,0}, const stf::Vec2d& offset = {0,0}) const final;
    inline void next() { if(m_curfrm < m_frames - 1u) ++m_curfrm; else m_curfrm = 0u; }
    inline void prev() { if(m_curfrm == 0) m_curfrm = m_frames - 1u; else --m_curfrm; }
    inline unsigned int frames() const { return m_frames; }

private:
    unsigned int m_realWidth = 0u;
    unsigned int m_frames = 0u;
    unsigned int m_curfrm = 0u;

    void readParams(std::ifstream &file) final;
    void readRect(std::ifstream &file) final;
};

}
#endif // ANIMSPRITE_HPP
