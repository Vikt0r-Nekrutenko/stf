#include "stf_py_utils.h"
#include "../stf_utils.h"

PyObject* get_delay(PyObject* self, PyObject* args)
{
    long framesPerSecond;
    if(!PyArg_ParseTuple(args, "l", &framesPerSecond))
        return NULL;
    double fps = STF_Delay(framesPerSecond);
    return PyFloat_FromDouble(fps);
}

// InputRecord constructor
static PyObject* input_record_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    InputRecord *self;
    self = (InputRecord*)type->tp_alloc(type, 0);
    self->type = 0;
    self->key = 0;
    return (PyObject*)self;
}

// InputRecord destructor
static void InputRecord_dealloc(InputRecord *self)
{
    Py_TYPE(self)->tp_free((PyObject *) self);
}

// InputRecord init proc
static int input_record_init(InputRecord *self, PyObject *args, PyObject *kwds)
{
    static char *kwlist[] = {"type", "key", NULL};
    PyArg_ParseTupleAndKeywords(args, kwds, "|i|i", kwlist, &self->type, &self->key);
    return 0;
}
