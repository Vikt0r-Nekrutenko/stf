#ifndef STF_PY_SPRITES_H
#define STF_PY_SPRITES_H

#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include "../stf_sprites.h"

typedef struct
{
    PyObject_HEAD
    STF_Sprite mSprite;
} Sprite;

#endif // STF_PY_SPRITES_H
