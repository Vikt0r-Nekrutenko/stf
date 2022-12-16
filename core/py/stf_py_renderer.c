#include "stf_py_renderer.h"
#include "../stf_renderer.h"
#include "../stf_utils.h"

PyObject* renderer_create(PyObject* self, PyObject* args)
{
    STF_RendererCreate();
    Py_INCREF(Py_None);
    return Py_None;
}

PyObject* renderer_destroy(PyObject* self, PyObject* args)
{
    STF_RendererDestroy();
    Py_INCREF(Py_None);
    return Py_None;
}

PyObject* renderer_display(PyObject* self, PyObject* args)
{
    STF_RendererDisplay();
    Py_INCREF(Py_None);
    return Py_None;
}

PyObject *renderer_clear(PyObject *self, PyObject *args)
{
    char sym;
    if(!PyArg_ParseTuple(args, "c", &sym))
        return NULL;
    STF_RendererClear(sym);
    Py_INCREF(Py_None);
    return Py_None;
}
