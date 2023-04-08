#include "stf_utils.h"

#ifdef WIN_SYS

#include <windows.h>

#else
#include <sys/ioctl.h>
#include <termios.h>
#include <err.h>
#include <unistd.h>

void setMode(int want_key);

#endif

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

void STF_itoa(int n, char *b)
{
    int i = 10, t = n, g = 0;
    if (n == 0)
    {
        b[0] = '0';
        b[1] = 0;
        return;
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
}

void STF_ftoa(float n, char *b)
{
    memset(b, 0, STR_BUFF_SIZE);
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

    long long pointpos = symcount;

    while(inum || symcount)
    {
        b[--symcount] = (inum % 10) + '0';
        inum /= 10;
    }

    b[pointpos] = '.';
    if(b[0]=='0'&&b[1]!='.')
    {
        b[0]='-';
    }

    int i = 0;
    while(i++ < 5)
    {
        b[++pointpos] = (int)(rpart * 10.f) % 10 + '0';
        rpart *= 10.f;
    }
}

void STF_PollInput(STF_InputRecord *input)
{
#ifdef WIN_SYS
    HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD ir[32];
    memset(input, 0, sizeof(*input));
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
                input->stfInputType = STF_INPUTTYPE_MOUSE;
                input->cursorX = ir[i].Event.MouseEvent.dwMousePosition.X;
                input->cursorY = ir[i].Event.MouseEvent.dwMousePosition.Y;

                if(ir[i].Event.MouseEvent.dwButtonState == FROM_LEFT_1ST_BUTTON_PRESSED)
                    input->stfMouseEvent = STF_MOUSE_EVENT_leftPressed;
                else if(ir[i].Event.MouseEvent.dwButtonState == RIGHTMOST_BUTTON_PRESSED)
                    input->stfMouseEvent = STF_MOUSE_EVENT_rightPressed;
            break;

            case KEY_EVENT:
                if(ir[i].Event.KeyEvent.bKeyDown){
                    input->stfInputType = STF_INPUTTYPE_KEYBOARD;
                    input->key = ir[i].Event.KeyEvent.uChar.AsciiChar;
                }
            break;
            }
        }
    }
#else
    setMode(1);
    fflush(stdout);
    struct timeval tv;
    fd_set fs;
    tv.tv_usec = tv.tv_sec = 0;
    FD_ZERO(&fs);
    FD_SET(STDIN_FILENO, &fs);
    select(STDIN_FILENO + 1, &fs, 0, 0, &tv);

    int key = 0;

    if (FD_ISSET(STDIN_FILENO, &fs))
    {
        key = getchar();
        if (key == 27 && getchar() == 91)
        {
            input->stfInputType  = STF_INPUTTYPE_MOUSE;
            int input_unused     = getchar();
            input->stfMouseEvent = getchar();
            input->cursorX       = getchar() - 33;
            input->cursorY       = getchar() - 33;
        }
        else
        {
            input->stfInputType = STF_INPUTTYPE_KEYBOARD;
            input->key          = key;
        }
        setMode(0);
    }
#endif
}

#ifndef WIN_SYS
void setMode(int want_key)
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
#endif

struct timespec diff(struct timespec start, struct timespec end)
{
    struct timespec temp;
    if ((end.tv_nsec - start.tv_nsec) < 0) {
        temp.tv_sec = end.tv_sec - start.tv_sec - 1;
        temp.tv_nsec = 1000000000 + end.tv_nsec - start.tv_nsec;
    } else {
        temp.tv_sec = end.tv_sec - start.tv_sec;
        temp.tv_nsec = end.tv_nsec - start.tv_nsec;
    }
    return temp;
}

double elpsdTime = 0.0, dt = 0.0;
float fps = 0.f;
int cntdFrms = 0;

typedef struct
{
#ifdef WIN_SYS
    struct
    {
        LARGE_INTEGER mFreq;
        LARGE_INTEGER mStart;
        BOOL mIsInit;
    };
#else
    struct timespec perfTime;
#endif
} Time;

#define nsecPerSec 1000000000.0

Time perfClock;
void start()
{
#ifdef WIN_SYS
    if(perfClock.mIsInit == FALSE)
    {
        QueryPerformanceFrequency(&perfClock.mFreq);
        perfClock.mIsInit = TRUE;
    }
    QueryPerformanceCounter(&perfClock.mStart);
#else
    clock_gettime(CLOCK_REALTIME, &perfClock.perfTime);
#endif
}

double now()
{
#ifdef WIN_SYS
    if(perfClock.mFreq.QuadPart == 0)
        return 1.0;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (double)(now.QuadPart - perfClock.mStart.QuadPart) / (double)perfClock.mFreq.QuadPart;
#else
    Time t;
    clock_gettime(CLOCK_REALTIME, &t.perfTime);
    return diff(perfClock.perfTime, t.perfTime).tv_nsec / nsecPerSec;
#endif
}

float STF_Delay(const int framesPerSecond)
{
    dt = now();
    start();

    if(dt < 1.0 / ((double)framesPerSecond))
#ifdef WIN_SYS
        Sleep((DWORD)((1.0 / ((double)framesPerSecond) - dt) * 1000.0));
#else
        usleep((useconds_t)((1.0 / ((double)framesPerSecond) - dt) * 1000000.0));
#endif
    cntdFrms++;
    elpsdTime += dt;

    if (elpsdTime > 1.0)
    {
      fps = (float)cntdFrms * 0.5f + fps * 0.5f;
      elpsdTime -= 1.0;
      cntdFrms = 0;
    }

    return fps;
}

double STF_GetDeltaTime()
{
    return dt;
}

