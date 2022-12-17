#include "stf_py_utils.h"
#include "../stf_utils.h"
#include "structmember.h"

#define COLOR 4

PyObject* get_delay(PyObject* self, PyObject* args)
{
    long framesPerSecond;
    if(!PyArg_ParseTuple(args, "l", &framesPerSecond))
        return NULL;
    double fps = STF_Delay(framesPerSecond);
    return PyFloat_FromDouble(fps);
}

// InputRecord constructor
static PyObject* InputRecord_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    InputRecord *self;
    self = (InputRecord*)type->tp_alloc(type, 0);
    self->mRecord.stfInputType = STF_INPUTTYPE_NONE;
    return (PyObject*)self;
}

// InputRecord destructor
static void InputRecord_dealloc(InputRecord *self)
{
    Py_TYPE(self)->tp_free((PyObject *) self);
}

// InputRecord init proc
static int InputRecord_init(InputRecord *self, PyObject *args, PyObject *kwds)
{
    static char *kwlist[] = {"type", "key", "mouse_event", "cursor_x", "cursor_y", NULL};
    PyArg_ParseTupleAndKeywords(args, kwds, "|iiiii", kwlist, &self->mRecord.stfInputType);
    return 0;
}

static PyObject* InputRecord_get_type(PyObject *self, PyObject *args)
{
    InputRecord *inprec;
    PyArg_ParseTuple(args, "O", &inprec);

    return Py_BuildValue("i", inprec->mRecord.stfInputType);
}

static PyObject* InputRecord_get_key(PyObject *self, PyObject *args)
{
    InputRecord *inprec;
    PyArg_ParseTuple(args, "O", &inprec);

    return Py_BuildValue("i", inprec->mRecord.key);
}

static PyObject* InputRecord_get_mouse_event(PyObject *self, PyObject *args)
{
    InputRecord *inprec;
    PyArg_ParseTuple(args, "O", &inprec);

    return Py_BuildValue("i", inprec->mRecord.stfMouseEvent);
}
static PyObject* InputRecord_get_x_cursor(PyObject *self, PyObject *args)
{
    InputRecord *inprec;
    PyArg_ParseTuple(args, "O", &inprec);

    return Py_BuildValue("i", inprec->mRecord.cursorX);
}

static PyObject* InputRecord_get_y_cursor(PyObject *self, PyObject *args)
{
    InputRecord *inprec;
    PyArg_ParseTuple(args, "O", &inprec);

    return Py_BuildValue("i", inprec->mRecord.cursorY);
}

static PyMethodDef InputRecord_methods[] =
{
    {"get_type",         InputRecord_get_type,          METH_VARARGS, "get type of input"},
    {"get_key",          InputRecord_get_key,           METH_VARARGS, "get pressed key"},
    {"get_mouse_event",  InputRecord_get_mouse_event,   METH_VARARGS, "get mouse event"},
    {"get_x_cursor",     InputRecord_get_x_cursor,      METH_VARARGS, "get cursor x coord"},
    {"get_y_cursor",     InputRecord_get_y_cursor,      METH_VARARGS, "get cursor y coord"},
    {NULL}
};

static PyTypeObject InputRecord_type = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "stf_py.InputRecord",
    .tp_doc	 = PyDoc_STR("input object"),
    .tp_basicsize = sizeof(InputRecord),
    .tp_itemsize  = 0,
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,
    .tp_new	  = InputRecord_new,
    .tp_init  = (initproc)InputRecord_init,
    .tp_dealloc = (destructor)InputRecord_dealloc,
    .tp_methods = InputRecord_methods
};

PyObject* poll_input(PyObject* self, PyObject* args)
{
    InputRecord *inprec;
    PyArg_ParseTuple(args, "O", &inprec);

    STF_PollInput(&inprec->mRecord);
    return Py_BuildValue("O", inprec);
}
