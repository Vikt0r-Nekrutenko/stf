#ifndef STF_UTILS_H
#define STF_UTILS_H

#include "global.hpp"

#ifdef __cplusplus
extern "C" {
#endif

#define STR_BUFF_SIZE 32

void STF_EXPORT *STF_itoa(int n, char *b);
void STF_EXPORT *STF_ftoa(float n, char *b);

#ifdef __cplusplus
}
#endif

#endif // STF_UTILS_H
