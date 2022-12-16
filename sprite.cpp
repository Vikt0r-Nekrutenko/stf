#include "sprite.hpp"
#include <cstring>

stf::Sprite::Sprite(const char *path)
{
    const int len = strlen(path);
    if(len > 4)
    {
        if(path[len - 4] == '.') {
            if(path[len - 3] == 's' && path[len - 2] == 'p' && path[len - 1] == 'r')
                STF_SpriteLoad(&mSprite, path);
            else if(path[len - 3] == 'b' && path[len - 2] == 'm' && path[len - 1] == 'p')
                STF_SpriteLoadFromBMP24WB(&mSprite, path);
        }
        else throw std::string{"wrong extension!"};
    }
}

stf::Sprite::~Sprite()
{
    STF_SpriteDestroy(&mSprite);
}

stf::AnimSpriteFromBMP24::AnimSpriteFromBMP24(const char *path, const int &clipWidth)
{
    const int len = strlen(path);
    if(len > 4)
    {
        if(path[len - 4] == '.') {
            if(path[len - 3] == 'b' && path[len - 2] == 'm' && path[len - 1] == 'p')
                STF_SpriteLoadFromBMP24WB(&mSprite, path);
        }
        else throw std::string{"wrong extension!"};
    }
    m_frames = mSprite.mWidth / clipWidth;
    m_realWidth = clipWidth;
}
