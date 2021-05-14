#include "window.hpp"
#include <chrono>
#include <thread>

using namespace std;
using namespace chrono;

stf::Window::Window(const Vec2f& size) 
: renderer(size)
{ }

void stf::Window::camUpdate(const Vec2f& obj_pos)
{
  camera = obj_pos - renderer.Size / 2;
}

int stf::Window::run()
{
  double dt = 0.0, elpsdTime = 0.0, fps = 0.0;
  size_t cntdFrms = 0ull;
        
  fputs("\e[?25l", stdout);
  while(true)
  {
    if (elpsdTime >= 1.0)
    {
      fps = cntdFrms / elpsdTime;
      elpsdTime = cntdFrms = 0;
    }
    int sym = 0;
    auto t1 = high_resolution_clock::now();
    stf::set_mode(1);
    if((sym = stf::get_key()))
    {
      if(sym == 'q') 
      {
        break;
      }
      keyEvents(sym);
    }

    renderer.clear();
    renderer.draw({12u, 0u}, "FPS: %d", (int)fps);
    update(dt);
    renderer.display();
    
    auto t2 = high_resolution_clock::now();
    dt = duration_cast<milliseconds>(t2-t1).count() / 1000.0;
    elpsdTime += dt;
    cntdFrms++;
  }
  return 0;
}