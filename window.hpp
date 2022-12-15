#pragma once
#include <unistd.h>

#include "vec2f.hpp"
#include "renderer.hpp"
 
namespace stf
{

typedef struct _MouseRecord
{
    int type;
    int x;
    int y;
} MouseRecord;

class STF_EXPORT Window
{
public:
    
    virtual ~Window() = default;
    virtual bool onUpdate(const float dt) = 0;
    virtual void keyEvents(const int key) = 0;
    virtual void mouseEvents(const MouseRecord &mr) = 0;
    
    void camUpdate(const Vec2f& obj_pos, const Vec2d& lim);
    int run(const int FPS = 30);

    void enableLog();
    void disableLog();
    
protected:
    
    stf::Renderer renderer;
    stf::Vec2f camera { 0.f, 0.f };
    bool logIsEnable = false;
};
}
