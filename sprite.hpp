#ifndef SPRITE_HPP
#define SPRITE_HPP

#include <fstream>
#include "vec2d.hpp"
#include "core/stf_sprites.h"

namespace stf {

class STF_EXPORT Sprite
{
public:
    Sprite(const char *path);
    virtual ~Sprite();

    inline const stf::Vec2d size() const { return { mSprite.mWidth, mSprite.mHeight }; }
    inline const STF_Sprite& sprite() const { return mSprite; }

protected:
    
    STF_Sprite mSprite;
};

class STF_EXPORT SpriteFromBMP : public Sprite
{
public:
    SpriteFromBMP(const char *path);
};

}

#endif // SPRITE_HPP
