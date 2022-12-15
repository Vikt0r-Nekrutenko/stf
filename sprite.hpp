#ifndef SPRITE_HPP
#define SPRITE_HPP

#include <fstream>
#include "renderer.hpp"

namespace stf {

class STF_EXPORT Sprite
{
public:
    Sprite(const char *path);
    virtual ~Sprite();

    virtual void show(stf::Renderer &renderer, bool isOnCenter = false, Vec2d pos = {0,0}, const stf::Vec2d& offset = {0,0}) const;

    inline const stf::Vec2d Size() const { return { mSprite.mWidth, mSprite.mHeight }; }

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
