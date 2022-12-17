#ifndef STF_PY_RENDERER_H
#define STF_PY_RENDERER_H

#define PY_SSIZE_T_CLEAN
#include <Python.h>

static PyObject* renderer_create(PyObject* self, PyObject* args);
static PyObject* renderer_destroy(PyObject* self, PyObject* args);
static PyObject* renderer_display(PyObject* self, PyObject* args);
static PyObject* renderer_clear(PyObject* self, PyObject* args);

static PyObject* renderer_draw(PyObject* self, PyObject* args);
static PyObject* renderer_draw_pixel(PyObject* self, PyObject* args);
static PyObject* renderer_draw_colored_pixel(PyObject* self, PyObject* args);
static PyObject* renderer_draw_text(PyObject* self, PyObject* args);
static PyObject* renderer_draw_int(PyObject* self, PyObject* args);
static PyObject* renderer_draw_float(PyObject* self, PyObject* args);

static PyObject* renderer_draw_sprite(PyObject* self, PyObject* args);

#endif // STF_PY_RENDERER_H
