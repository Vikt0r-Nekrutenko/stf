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

static PyObject* Sprite_new(PyTypeObject *type, PyObject *args, PyObject *kwds);
static void Sprite_dealloc(Sprite *self);
static PyObject* Sprite_get_width(PyObject *self, PyObject *args);
static PyObject* Sprite_get_height(PyObject *self, PyObject *args);
static PyObject* Sprite_load(PyObject* self, PyObject* args);
static PyObject* Sprite_loadFromBMP24(PyObject* self, PyObject* args);
static PyObject* Sprite_loadFromBMP24WB(PyObject* self, PyObject* args);

#endif // STF_PY_SPRITES_H
