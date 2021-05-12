#pragma once
#include <ctime>
#include <unistd.h>

#include "utils.hpp"
#include "renderer.hpp"
 
namespace stf
{
class Window
{
    public:
    
    Window(const Vec2d<uint8_t>& size);
    
    virtual void update(const float dt) = 0;
    
    virtual void keyEvents(const int key) = 0;
    
    int run();
    
    protected:
    
    stf::Renderer renderer;
};
}