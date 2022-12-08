#pragma once
#include <unistd.h>

#include "utils.hpp"
#include "renderer.hpp"
 
namespace stf
{
class STF_EXPORT Window
{
    public:
    
    Window();

    Window(const Vec2d& size);

    virtual ~Window() = default;
    
    virtual bool onUpdate(const float dt) = 0;
    
    virtual void keyEvents(const int key) = 0;

    virtual void mouseEvents(const MouseRecord &mr) = 0;
    
    void camUpdate(const Vec2f& obj_pos, const Vec2d& lim);

    void enableLog();
    void disableLog();
    
    int run(const int FPS = 30);
    
    protected:
    
    stf::Renderer renderer;
    stf::Vec2f camera { 0.f, 0.f };
    bool logIsEnable = false;
    
    private:

    Vec2d getWindowMaxSize() const;
    InputRecord getInput() const;
    #ifndef WIN_SYS
    void setMode(int want_key) const;
    int getKey() const;
    #endif
};
}
