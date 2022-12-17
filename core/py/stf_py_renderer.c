#include "stf_py_renderer.h"
#include "stf_py_sprites.h"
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

PyObject* renderer_draw(PyObject* self, PyObject* args)
{
    long x;
    PyObject* item = PyTuple_GetItem(args, 0);
    x = PyLong_AsLong(item);

    long y;
    item = PyTuple_GetItem(args, 1);
    y = PyLong_AsLong(item);

    char *format;
    item = PyTuple_GetItem(args, 2);
    PyObject* unicodePystr = PyUnicode_FromObject(item);
    PyObject* bytePystr = PyUnicode_AsASCIIString(unicodePystr);
    format = PyBytes_AsString(bytePystr);

    unsigned long long it = 0, paramsN = 3;
    for (const char *ptr = format; *ptr != '\0'; ptr++)
    {
      if (*ptr == '%')
      {
        ptr++;
        if(*ptr == 'f')
        {
            item = PyTuple_GetItem(args, paramsN++);
            char buff[32];
            STF_ftoa((float)PyFloat_AsDouble(item), buff);
            STF_RendererDrawText(x + (long)it, y, buff);
            it += strlen(buff);
        }
        else if(*ptr == 'd')
        {
            item = PyTuple_GetItem(args, paramsN++);
            char buff[32];
            STF_itoa(PyLong_AsLong(item), buff);
            STF_RendererDrawText(x + (long)it, y, buff);
            it += strlen(buff);
        }
        else if(*ptr == 'c')
        {
            char *string;
            item = PyTuple_GetItem(args, paramsN++);
            unicodePystr = PyUnicode_FromObject(item);
            bytePystr = PyUnicode_AsASCIIString(unicodePystr);
            string = PyBytes_AsString(bytePystr);

            STF_RendererDrawPixel(x + (long)it++, y, string[0]);
        }
        else if(*ptr == 's')
        {
            char *string;
            item = PyTuple_GetItem(args, paramsN++);
            unicodePystr = PyUnicode_FromObject(item);
            bytePystr = PyUnicode_AsASCIIString(unicodePystr);
            string = PyBytes_AsString(bytePystr);
            STF_RendererDrawText(x + (long)it, y, string);
            it += strlen(string);
        }
      }
      else
      {
        STF_RendererDrawPixel(x + (long)it, y, *ptr);
        it++;
      }
    }

    Py_INCREF(Py_None);
    return Py_None;

}

PyObject* renderer_draw_pixel(PyObject* self, PyObject* args)
{
    long x, y;
    char sym;

    if(!PyArg_ParseTuple(args, "llc", &x, &y, &sym))
        return NULL;
    STF_RendererDrawPixel(x, y, sym);
    Py_INCREF(Py_None);
    return Py_None;
}

static PyObject* renderer_draw_colored_pixel(PyObject* self, PyObject* args)
{
    long x, y;
    char sym;
    unsigned char col;
    if(!PyArg_ParseTuple(args, "llcb", &x, &y, &sym, &col))
        return NULL;
    STF_RendererDrawColoredPixel(x, y, sym, col);
    Py_INCREF(Py_None);
    return Py_None;
}

PyObject* renderer_draw_text(PyObject* self, PyObject* args)
{
    long x, y;
    char *str;
    if(!PyArg_ParseTuple(args, "lls", &x, &y, &str))
        return NULL;
    STF_RendererDrawText(x, y, str);
    Py_INCREF(Py_None);
    return Py_None;
}

PyObject* renderer_draw_int(PyObject* self, PyObject* args)
{
    long x, y, n;
    if(!PyArg_ParseTuple(args, "lll", &x, &y, &n))
        return NULL;
    STF_RendererDrawInt(x, y, n);
    Py_INCREF(Py_None);
    return Py_None;
}

PyObject* renderer_draw_float(PyObject* self, PyObject* args)
{
    long x, y;
    double n;
    if(!PyArg_ParseTuple(args, "lld", &x, &y, &n))
        return NULL;
    STF_RendererDrawFloat(x, y, (float)n);
    Py_INCREF(Py_None);
    return Py_None;
}

PyObject *renderer_draw_sprite(PyObject *self, PyObject *args)
{
    Sprite *sprite;
    long x, y;
    if(!PyArg_ParseTuple(args, "Oll", &sprite, &x, &y))
        return NULL;
    STF_RendererDrawSprite(&sprite->mSprite, x, y);
    Py_INCREF(Py_None);
    return Py_None;
}
