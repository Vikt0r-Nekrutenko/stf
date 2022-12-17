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

static PyObject* sprite_destroy(PyObject* self, PyObject* args);
static PyObject* sprite_load(PyObject* self, PyObject* args);
static PyObject* sprite_loadFromBMP24(PyObject* self, PyObject* args);
static PyObject* sprite_loadFromBMP24WB(PyObject* self, PyObject* args);

#endif // STF_PY_SPRITES_H
