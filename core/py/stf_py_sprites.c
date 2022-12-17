#include "stf_py_sprites.h"

// Sprite constructor
PyObject* Sprite_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    Sprite *self;
    self = (Sprite*)type->tp_alloc(type, 0);
    self->mSprite.mWidth = 0;
    self->mSprite.mHeight = 0;
    self->mSprite.mPixels = 0;
    return (PyObject*)self;
}

// Sprite destructor
void Sprite_dealloc(Sprite *self)
{
    STF_SpriteDestroy(&self->mSprite);
    Py_TYPE(self)->tp_free((PyObject *) self);
}

int Sprite_init(Sprite *self, PyObject *args, PyObject *kwds)
{
    static char *kwlist[] = {"file_name", NULL};
    char *path;
    PyArg_ParseTupleAndKeywords(args, kwds, "s", kwlist, &path);

    unsigned long long len = strlen(path);
    if(path[len - 3] == 'b' && path[len - 2] == 'm' && path[len - 1] == 'p')
        STF_SpriteLoadFromBMP24WB(&self->mSprite, path);
    return 0;
}

PyObject* Sprite_get_width(PyObject *self, PyObject *args)
{
    Sprite *sprite;
    PyArg_ParseTuple(args, "O", &sprite);

    return Py_BuildValue("i", sprite->mSprite.mWidth);
}

PyObject* Sprite_get_height(PyObject *self, PyObject *args)
{
    Sprite *sprite;
    PyArg_ParseTuple(args, "O", &sprite);

    return Py_BuildValue("i", sprite->mSprite.mHeight);
}

PyObject* Sprite_loadFromBMP24(PyObject *self, PyObject *args)
{
    Sprite *sprite;
    char *path;
    PyArg_ParseTuple(args, "Os", &sprite, &path);

    unsigned long long len = strlen(path);
    if(path[len - 3] == 'b' && path[len - 2] == 'm' && path[len - 1] == 'p') {
        STF_SpriteDestroy(&sprite->mSprite);
        STF_SpriteLoadFromBMP24WB(&sprite->mSprite, path);
    }
    return (PyObject*)sprite;
}

static PyMethodDef Sprite_methods[] =
{
    {"get_width",       Sprite_get_width,       METH_VARARGS, "get sprite width"},
    {"get_height",      Sprite_get_height,      METH_VARARGS, "get sprite height"},
    {"loadFromBMP24",   Sprite_loadFromBMP24,   METH_VARARGS, "load from BMP 24bit"},
    {NULL}
};

static PyTypeObject Sprite_type =
{
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "stf_py.InputRecord",
    .tp_doc	 = PyDoc_STR("input object"),
    .tp_basicsize = sizeof(Sprite),
    .tp_itemsize  = 0,
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,
    .tp_new	  = Sprite_new,
    .tp_init  = (initproc)Sprite_init,
    .tp_dealloc = (destructor)Sprite_dealloc,
    .tp_methods = Sprite_methods
};
