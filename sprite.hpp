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

protected:
    
    STF_Sprite mSprite;
};

class STF_EXPORT SpriteFromBMP
{
public:
    SpriteFromBMP(const char *path);
    ~SpriteFromBMP();

    inline const stf::Vec2d size() const { return { mSprite.mWidth, mSprite.mHeight }; }
    inline const STF_Sprite& sprite() const { return mSprite; }

protected:
    
    STF_Sprite mSprite; 
};

class STF_EXPORT AnimSpriteFromBMP : public SpriteFromBMP
{
public:
    AnimSpriteFromBMP(const char *path, const int &clipWidth);

    inline void next() { if(m_curfrm < m_frames - 1u) ++m_curfrm; else m_curfrm = 0u; }
    inline void prev() { if(m_curfrm == 0) m_curfrm = m_frames - 1u; else --m_curfrm; }
    inline unsigned int frames() const { return m_frames; }
    inline unsigned int currentFrame() const { return m_curfrm; }
    inline unsigned int clipWidth() const { return m_realWidth; }

private:

    unsigned int m_realWidth = 0u;
    unsigned int m_frames = 0u;
    unsigned int m_curfrm = 0u;
};

}

#endif // SPRITE_HPP
