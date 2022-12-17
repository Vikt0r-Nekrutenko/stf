#ifndef STF_PY_UTILS_H
#define STF_PY_UTILS_H

#define PY_SSIZE_T_CLEAN
#include <Python.h>

typedef struct {
    PyObject_HEAD
    int stfInputType;
    int key;
    int stfMouseEvent;
    int cursorX;
    int cursorY;
} InputRecord;

static PyObject* get_delay(PyObject* self, PyObject* args);
static PyObject* poll_input(PyObject* self, PyObject* args);

#endif // STF_PY_UTILS_H
