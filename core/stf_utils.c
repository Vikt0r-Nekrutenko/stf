#include "stf_utils.h"

void STF_EXPORT *STF_itoa(int n, char *b)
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

void STF_EXPORT *STF_ftoa(float n, char *b)
{

}
