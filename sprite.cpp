#include "sprite.hpp"
#include <cstring>

stf::Sprite::Sprite(const char *path)
{
    mSprite = STF_SpriteLoad(path);
}

stf::Sprite::~Sprite()
{
    STF_SpriteDestroy(&mSprite);
}

void stf::Sprite::show(stf::Renderer &renderer, bool isOnCenter, stf::Vec2d pos, const Vec2d &offset) const
{
    if(isOnCenter && pos == Vec2d{0,0}) {
        pos += renderer.Size / 2 - Size() / 2 + offset;
    }
    STF_RendererDrawSprite(&mSprite, pos.x, pos.y);
}

stf::SpriteFromBMP::SpriteFromBMP(const char *path)
    : Sprite(path)
{
    mSprite = STF_SpriteLoadFromBMP24WB(path);
}
