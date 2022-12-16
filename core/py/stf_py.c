#include "stf_py_renderer.c"

static PyMethodDef stf_py_def[] =
{
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef stf_py_module =
{
    PyModuleDef_HEAD_INIT,
    "stf_py",
    NULL,
    -1,
    stf_py_def
};

PyMODINIT_FUNC PyInit_stf_py_module()
{
    PyObject* m = PyModule_Create(&stf_py_module);
    return m;
}
