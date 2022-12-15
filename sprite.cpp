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

stf::SpriteFromBMP::SpriteFromBMP(const char *path)
    : Sprite(path)
{
    mSprite = STF_SpriteLoadFromBMP24WB(path);
}
