#include "sprite.hpp"
#include <cstring>

stf::Sprite::Sprite(const char *path)
{
    STF_SpriteLoad(&mSprite, path);
}

stf::Sprite::~Sprite()
{
    STF_SpriteDestroy(&mSprite);
}

stf::SpriteFromBMP::SpriteFromBMP(const char *path)
{
    STF_SpriteLoadFromBMP24WB(&mSprite, path);
}

stf::AnimSpriteFromBMP::AnimSpriteFromBMP(const char *path, const int &clipWidth)
    : SpriteFromBMP(path)
{
    m_frames = mSprite.mWidth / clipWidth;
    m_realWidth = clipWidth;
}
