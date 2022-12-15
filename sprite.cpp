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
    : Sprite()
{
    mSprite = STF_SpriteLoadFromBMP24WB(path);
}

stf::AnimSpriteFromBMP::AnimSpriteFromBMP(const char *path, const int &clipWidth)
    : SpriteFromBMP(path)
{
    m_frames = mSprite.mWidth / clipWidth;
    m_realWidth = clipWidth;
}
