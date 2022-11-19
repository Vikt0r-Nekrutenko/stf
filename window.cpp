#include "window.hpp"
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

stf::Window::Window()
  : renderer(getWindowMaxSize())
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

void stf::Window::enableLog()
{
    logIsEnable = true;
}

void stf::Window::disableLog()
{
    logIsEnable = false;
}

stf::Vec2d stf::Window::getWindowMaxSize() const
{
    #ifndef WIN_SYS

    winsize ws;
    int fd;

    fd = open("/dev/tty", O_RDWR);
    if (fd < 0) err(1, "/dev/tty");

    if (ioctl(fd, TIOCGWINSZ, &ws) < 0) err(1, "/dev/tty");

    close(fd);
    return {ws.ws_col, ws.ws_row};

    #else
    
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return { csbi.srWindow.Right + 1, csbi.srWindow.Bottom + 1 };
    
    #endif
}

int stf::Window::run(const int FPS)
{
  auto setCursorVisibility = [](bool visibility){
  
  #ifndef WIN_SYS
  
  if(visibility)
    system("stty echo");
  printf("\33[?25%c\33[?1000%c", (!visibility ? 'l' : 'h'),
                                (!visibility ? 'h' : 'l'));
  
  #else
  
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = visibility;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
  #endif
  };

  setCursorVisibility(false);

  time_t tB = clock();
  time_t tE = clock();

  time_t elpsdTime = 0, dt = 0;
  float fps = FPS;
  size_t cntdFrms = 0ull;

  while(true)
  {
    tB = clock();
    dt = tB - tE;
    tE = clock();
    cntdFrms++;
    elpsdTime += dt;

    if(dt < 1000 / FPS) {
        this_thread::sleep_for(milliseconds(1000 / FPS - (clock() - tB)));
    }

    if (elpsdTime / (double) CLOCKS_PER_SEC * 1000.0 > 1000.0)
    {
      fps = cntdFrms;
      elpsdTime -= CLOCKS_PER_SEC;
	  cntdFrms = 0;
      stf::Renderer::log<<stf::endl<< stf::Time(nullptr).timeAsString();
    }
//    stf::Renderer::log<<stf::endl<< fps;

    #ifndef WIN_SYS

    setMode(1);
    
    #endif

    InputRecord inp = getInput();

    switch (inp.type)
    {
    case InputType::none:                                       break;
    case InputType::keyboard:   keyEvents(inp.keyRecord);       break;
    case InputType::mouse:      mouseEvents(inp.mouseRecord);   break;
    }

    renderer.clear();

    renderer.draw({0u, 0u}, "FPS: %f", fps);

    if(logIsEnable) {
        int y = 0;
        for(auto &vec : stf::Renderer::log.stream()) {
            int hOff = 0;
            for(auto &str : vec) {
                renderer.drawText({Renderer::log.x() + hOff, Renderer::log.y() + y}, str.c_str());
                hOff += str.length();
            }
            ++y;
        }
    }
    if(!onUpdate(dt)) break;

    renderer.display();
    
  }

  setCursorVisibility(true);
  
  return 0;
}

stf::InputRecord stf::Window::getInput() const
{
  InputRecord new_inp;
  memset(&new_inp, 0, sizeof(new_inp));
    
    #ifndef WIN_SYS
    
    struct timeval tv;
    fd_set fs;
    tv.tv_usec = tv.tv_sec = 0;
    FD_ZERO(&fs);
    FD_SET(STDIN_FILENO, &fs);
    select(STDIN_FILENO + 1, &fs, 0, 0, &tv);

    int key = 0;
    
    if (FD_ISSET(STDIN_FILENO, &fs)) {
        key = getchar();
        if (key == 27 && getchar() == 91)
        {
            new_inp.type = InputType::mouse;
            new_inp.mouseRecord.unused  = getchar();
            new_inp.mouseRecord.type    = (MouseInputType)getchar();
            new_inp.mouseRecord.x       = getchar() - 33;
            new_inp.mouseRecord.y       = getchar() - 33;
        }
        else {
            new_inp.type      = InputType::keyboard;
            new_inp.keyRecord = key;
        }
        setMode(0);
    }
    
    #else

    HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD ir[32];
    DWORD n;

    GetNumberOfConsoleInputEvents(in, &n);
    if (n > 0)
    {
      ReadConsoleInputA(in, ir, n, &n);

      for (DWORD i = 0; i < n; i++)
      {
        switch (ir[i].EventType)
        {
        case MOUSE_EVENT:
        new_inp.type = InputType::mouse;
        new_inp.mouseRecord.unused = 0;
        new_inp.mouseRecord.x = ir[i].Event.MouseEvent.dwMousePosition.X;
        new_inp.mouseRecord.y = ir[i].Event.MouseEvent.dwMousePosition.Y;
        if (ir[i].Event.MouseEvent.dwButtonState == FROM_LEFT_1ST_BUTTON_PRESSED) new_inp.mouseRecord.type = MouseInputType::leftPressed;
        else if(ir[i].Event.MouseEvent.dwButtonState == RIGHTMOST_BUTTON_PRESSED) new_inp.mouseRecord.type = MouseInputType::rightPressed;
        break;

        case KEY_EVENT:
            if(ir[i].Event.KeyEvent.bKeyDown){
                new_inp.type = InputType::keyboard;
                new_inp.keyRecord = ir[i].Event.KeyEvent.uChar.AsciiChar;
            }
        break;
        }
      }
    }

    #endif
    
    return new_inp;
}

#ifndef WIN_SYS
void stf::Window::setMode(int want_key) const
{
  static struct termios old, newt;
	if (!want_key) {
		tcsetattr(STDIN_FILENO, TCSANOW, &old);
		return;
	}
    
	tcgetattr(STDIN_FILENO, &old);
	newt = old;
	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

int stf::Window::getKey() const
{
  int c = 0;
	struct timeval tv;
	fd_set fs;
	tv.tv_usec = tv.tv_sec = 0;
	FD_ZERO(&fs);
	FD_SET(STDIN_FILENO, &fs);
	select(STDIN_FILENO + 1, &fs, 0, 0, &tv);
    
	if (FD_ISSET(STDIN_FILENO, &fs)) {
		c = getchar();
		setMode(0);
	}
	return c;
}
#endif
