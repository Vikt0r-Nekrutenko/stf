#include "utils.hpp"

#include <termios.h>
#include <fcntl.h>
#include <cstdlib>
#include <stdio.h>
#include <unistd.h>
#include <err.h>

winsize stf::getws()
{
    winsize ws;
    int fd;

    fd = open("/dev/tty", O_RDWR);
    if (fd < 0) err(1, "/dev/tty");

    if (ioctl(fd, TIOCGWINSZ, &ws) < 0) err(1, "/dev/tty");

    close(fd);
    return ws;
}

char *stf::itostr(int n, char* b)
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

char *stf::ftostr(double n, char* buff, const uint8_t max_sym)
{
  memset(buff, 0, str_buff_size);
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
	  buff[--symcount] = (inum % 10) + '0';
	  inum /= 10;
	}
	
	if(buff[0]=='0'&&buff[1]!='.') buff[0]='-';
	
	buff[pointpos] = '.';
	int i = 0;
  while(i++ < max_sym) 
  {
    buff[++pointpos] = (int)(rpart * 10.f) % 10 + '0';
    rpart *= 10.f;
  }
  return buff;
}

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