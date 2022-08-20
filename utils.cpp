#include "utils.hpp"

#include <cstdlib>
#include <stdio.h>
#include <cstring>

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
