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
    
    Window(const uint8_t w, const uint8_t h);
    
    virtual void update(const float dt) = 0;
    
    virtual void keyEvents(const int key) = 0;
    
    int run();
    
    protected:
    
    stf::Renderer renderer;
};
}