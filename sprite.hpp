#ifndef SPRITE_HPP
#define SPRITE_HPP

#include <fstream>
#include "vec2d.hpp"
#include "core/stf_sprites.h"

namespace stf {

class STF_EXPORT Sprite
{
public:
    Sprite() = default;
    Sprite(const char *path);
    virtual ~Sprite();

    inline const stf::Vec2d size() const { return { mSprite.mWidth, mSprite.mHeight }; }
    inline const STF_Sprite& sprite() const { return mSprite; }

private:
    
    STF_Sprite mSprite {0,0,nullptr};
};

class STF_EXPORT AnimSpriteFromBMP24
{
public:
    AnimSpriteFromBMP24(const char *path, const int &clipWidth);

    inline void next() { m_curfrm = m_curfrm < m_frames - 1u ? m_curfrm + 1 : 0u; }
    inline void prev() { m_curfrm = m_curfrm == 0 ? m_frames - 1u : m_curfrm - 1; }
    inline unsigned int frames() const { return m_frames; }
    inline unsigned int currentFrame() const { return m_curfrm; }
    inline unsigned int clipWidth() const { return m_realWidth; }
    inline const stf::Vec2d size() const { return { mSprite.mWidth, mSprite.mHeight }; }
    inline const STF_Sprite& sprite() const { return mSprite; }

private:

    STF_Sprite mSprite {0,0,nullptr};
    unsigned int m_realWidth = 0u;
    unsigned int m_frames = 0u;
    unsigned int m_curfrm = 0u;
};

}

#endif // SPRITE_HPP
