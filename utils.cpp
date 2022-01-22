#include "utils.hpp"

#include <cstdlib>
#include <stdio.h>
#include <cstring>

#ifndef WIN_SYS
#include <termios.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#else
#include <windows.h>
#endif

stf::Vec2d stf::getws()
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

char *stf::tostr(int n, char* b)
{
    int i = 10, t = n, g = 0;
    if (n == 0)
    {
        b[0] = '0';
        b[1] = 0;
        return b;
    }
    while(t) 
    { 
        t /= i;
        g++; 
    }
    if (n < 0)
    {
        b[0] = '-';
        n = -n;
        g++;
    }
    b[g] = 0;
    while(n) 
    { 
        b[--g] = n % i + '0'; 
        n /= i; 
    }
    return b;
}

char *stf::tostr(double n, char* b)
{
  memset(b, 0, str_buff_size);
  long long inum;
  long long symcount = 1;
  
  if(n < 0)
  {
    n = -n;
    symcount = 2;
  }
  inum = (long long)n;
  
  long long l = 10;
	double rpart = n - inum;
	
	while(inum / l) { symcount++; l *= 10; } 
	
	int pointpos = symcount;
	
	while(inum || symcount)
	{
	  b[--symcount] = (inum % 10) + '0';
	  inum /= 10;
	}
	
	b[pointpos] = '.';
	if(b[0]=='0'&&b[1]!='.') b[0]='-';
	
	int i = 0;
  while(i++ < 5) 
  {
    b[++pointpos] = (int)(rpart * 10.f) % 10 + '0';
    rpart *= 10.f;
  }
  return b;
}

#ifndef WIN_SYS
void stf::set_mode(int want_key)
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

int stf::get_key()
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
		set_mode(0);
	}
	return c;
}
#endif

stf::InputRecord stf::get_input()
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
        set_mode(0);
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

stf::Time::Time(time_t *t)
{
    auto raw = time(t);
    auto now = std::localtime(&raw);

    m_year = now->tm_year;
    m_month = now->tm_mon;
    m_day = now->tm_mday;
    m_hours = now->tm_hour;
    m_minutes = now->tm_min;
    m_seconds = now->tm_sec;

    m_year += 1900;
    m_month += 1;
}

stf::Time::Time(uint32_t year, uint32_t month, uint32_t day, uint32_t hours, uint32_t minutes, uint32_t seconds)
    : m_year(year), m_month(month), m_day(day), m_hours(hours), m_minutes(minutes), m_seconds(seconds)
{
}

time_t stf::Time::asRaw() const
{
    uint64_t rawdt = 0;
    uint64_t sec = m_seconds;                 rawdt |= sec;
    uint64_t min = m_minutes;   min <<= 0x08; rawdt |= min;
    uint64_t hor = m_hours;     hor <<= 0x10; rawdt |= hor;
    uint64_t day = m_day;       day <<= 0x18; rawdt |= day;
    uint64_t mon = m_month;     mon <<= 0x20; rawdt |= mon;
    uint64_t yer = m_year;      yer <<= 0x28; rawdt |= yer;

    return rawdt;
}

std::string stf::Time::dateAsString() const {
    return std::string(std::to_string(m_year) + "-" +
                       twoDigitsConvert(m_month) + "-" +
                       twoDigitsConvert(m_day));
}

std::string stf::Time::timeAsString() const {
    return std::string(twoDigitsConvert(m_hours) + ":" +
                       twoDigitsConvert(m_minutes) + ":" +
                       twoDigitsConvert(m_seconds));
}

std::string stf::Time::asString() const {
    return dateAsString() + " " + timeAsString();
}

bool stf::Time::operator ==(const stf::Time &t) const
{
    return asRaw() == t.asRaw();
}

bool stf::Time::operator !=(const Time &t) const
{
    return asRaw() != t.asRaw();
}

bool stf::Time::operator >(const Time &t) const
{
    return asRaw() > t.asRaw();
}

bool stf::Time::operator <(const Time &t) const
{
    return asRaw() < t.asRaw();
}

bool stf::Time::operator >=(const Time &t) const
{
    return asRaw() >= t.asRaw();
}

bool stf::Time::operator <=(const Time &t) const
{
    return asRaw() <= t.asRaw();
}

std::string stf::Time::twoDigitsConvert(int value) const {
    return (value < 10 ? "0" + std::to_string(value) : std::to_string(value));
}
