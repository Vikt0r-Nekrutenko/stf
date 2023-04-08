#include "window.hpp"
#include "core/stf_utils.h"
#include <chrono>
#include <thread>
#include <ctime>
#include <cstring>

#ifndef WIN_SYS
#include <termios.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#else
#include <windows.h>
#endif

using namespace std;
using namespace chrono;

void stf::Window::camUpdate(const Vec2f& obj_pos, const Vec2d& lim)
{
    if(lim == Vec2d(0,0))
    {
        camera.x = obj_pos.x - renderer.Size.x / 2;
        camera.y = obj_pos.y - renderer.Size.y / 2;
        return;
    }

    const float rw = renderer.Size.x / 2;
    const float rh = renderer.Size.y / 2;

    if(obj_pos.x > rw && obj_pos.x < lim.x - rw+3)
    {
        camera.x = obj_pos.x - rw;
    }

    if(obj_pos.y > rh && obj_pos.y < lim.y - rh+3)
    {
        camera.y = obj_pos.y - rh;
    }
}

void stf::Window::enableLog()
{
    logIsEnable = true;
}

void stf::Window::disableLog()
{
    logIsEnable = false;
}

int stf::Window::run(const int FPS)
{
    float fps = FPS;
    double dt = 0.0;

    while(true)
    {
        fps = STF_Delay(FPS);
        dt = STF_GetDeltaTime();

        STF_InputRecord rec;
	memset(&rec, 0, sizeof(STF_InputRecord));
        STF_PollInput(&rec);

        switch (rec.stfInputType)
        {
        case STF_INPUTTYPE_NONE:
            break;

        case STF_INPUTTYPE_KEYBOARD: 
        	keyEvents(rec.key);
            break;

        case STF_INPUTTYPE_MOUSE:
            mouseEvents(MouseRecord{rec.stfMouseEvent, rec.cursorX, rec.cursorY});
            break;
        }

        renderer.clear();

        if(logIsEnable) {
            uint32_t y = 0;
            for(auto &vec : stf::Renderer::log.stream()) {
                uint32_t hOff = 0;
                for(auto &str : vec) {
                    renderer.drawText({(int)(Renderer::log.x() + hOff), (int)(Renderer::log.y() + y)}, str.c_str());
                    hOff += str.length();
                }
                ++y;
            }
        }
        if(!onUpdate(dt)) break;
        renderer.draw({0u, 0u}, "FPS: %f", fps);

        renderer.display();
    }

    return 0;
}
