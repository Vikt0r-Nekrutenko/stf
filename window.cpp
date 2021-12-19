#include "window.hpp"
#include <chrono>
#include <thread>

using namespace std;
using namespace chrono;

stf::Window::Window()
  { }

stf::Window::Window(const Vec2d& size) 
  : renderer(size)
  { }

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

int stf::Window::run()
{
  double dt = 0.0, elpsdTime = 0.0, fps = 0.0;
  size_t cntdFrms = 0ull;
  
  #ifndef WIN_SYS
  
  system("echo \"\\e[?25l\"\"\\e[?1000h\"");
  
  #else

  auto setCursorVisibility = [](bool visibility){
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = visibility;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
  };

  setCursorVisibility(false);

  #endif

  while(true)
  {
    if (elpsdTime >= 1.0)
    {
      fps = cntdFrms / elpsdTime;
      elpsdTime = cntdFrms = 0;
    }

    auto t1 = high_resolution_clock::now();

    #ifndef WIN_SYS

    stf::set_mode(1);
    
    #endif

    InputRecord inp = get_input();

    if(inp.type == InputType::keyboard && inp.keyRecord == 'q') break;

    switch (inp.type)
    {
    case InputType::none:                                       break;
    case InputType::keyboard:   keyEvents(inp.keyRecord);       break;
    case InputType::mouse:      mouseEvents(inp.mouseRecord);   break;
    }

    renderer.clear();

    renderer.draw({0u, 0u}, "FPS: %d", int(fps));
    if(!onUpdate(float(dt))) break;

    renderer.display();
    
    auto t2 = high_resolution_clock::now();
    dt = duration_cast<milliseconds>(t2-t1).count() / 1000.0;
    elpsdTime += dt;
    cntdFrms++;
  }

  #ifndef WIN_SYS
  
  system("stty echo && echo \"\\e[?1000l\"");
  
  #else
  
  setCursorVisibility(true);

  #endif
  
  return 0;
}
