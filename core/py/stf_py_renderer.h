#ifndef STF_PY_RENDERER_H
#define STF_PY_RENDERER_H

#define PY_SSIZE_T_CLEAN
#include <Python.h>

static PyObject* renderer_create(PyObject* self, PyObject* args);
static PyObject* renderer_destroy(PyObject* self, PyObject* args);
static PyObject* renderer_display(PyObject* self, PyObject* args);
static PyObject* renderer_clear(PyObject* self, PyObject* args);
static PyObject* renderer_draw(PyObject* self, PyObject* args);
static PyObject* get_delay(PyObject* self, PyObject* args);

#endif // STF_PY_RENDERER_H
