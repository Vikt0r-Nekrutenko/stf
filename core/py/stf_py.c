#include "stf_py_renderer.c"
#include "stf_py_utils.c"
#include "stf_py_sprites.c"

static PyMethodDef stf_py_def[] =
{
    {"renderer_create", 			renderer_create, 	 			METH_NOARGS, "create the singletone renderer"},
    {"renderer_display", 			renderer_display, 	 			METH_NOARGS, "display the renderer"},
    {"renderer_destroy", 			renderer_destroy, 	 			METH_NOARGS, "destroy the renderer"},
    {"renderer_clear", 				renderer_clear, 	 			METH_VARARGS, "clear the renderer"},
    {"renderer_draw", 				renderer_draw,		 			METH_VARARGS, "draw something"},
    {"renderer_draw_pixel", 		renderer_draw_pixel, 			METH_VARARGS, "draw a pixel"},
    {"renderer_draw_colored_pixel", renderer_draw_colored_pixel, 	METH_VARARGS, "draw a colored pixel"},
    {"renderer_draw_text", 			renderer_draw_text,  		 	METH_VARARGS, "draw a text"},
    {"renderer_draw_int", 			renderer_draw_int,   			METH_VARARGS, "draw a int number"},
    {"renderer_draw_float", 		renderer_draw_float, 			METH_VARARGS, "draw a float number"},
    {"renderer_draw_sprite", 		renderer_draw_sprite, 			METH_VARARGS, "draw a sprite"},
    {"get_delay", 					get_delay, 			 			METH_VARARGS, "get delay"},
    {"poll_input",					poll_input,						METH_VARARGS,  "poll input"},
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

void stf_py_exportDefs(PyObject *module)
{
    // input constants
    PyModule_AddIntConstant(module, "None_input_type",      STF_INPUTTYPE_NONE);
    PyModule_AddIntConstant(module, "Keyboard_input_type",  STF_INPUTTYPE_KEYBOARD);
    PyModule_AddIntConstant(module, "Mouse_input_type",     STF_INPUTTYPE_MOUSE);

    PyModule_AddIntConstant(module, "LPressed_mouse_event", STF_MOUSE_EVENT_leftPressed);
    PyModule_AddIntConstant(module, "RPressed_mouse_event", STF_MOUSE_EVENT_rightPressed);
    PyModule_AddIntConstant(module, "WPressed_mouse_event", STF_MOUSE_EVENT_wheelPressed);
    PyModule_AddIntConstant(module, "Released_mouse_event", STF_MOUSE_EVENT_buttonReleased);
    PyModule_AddIntConstant(module, "WDown_mouse_event",    STF_MOUSE_EVENT_wheelDown);
    PyModule_AddIntConstant(module, "WUp_mouse_event",      STF_MOUSE_EVENT_wheelUp);

    // renderer colors constants
    PyModule_AddIntConstant(module, "Black",    STF_Black);
    PyModule_AddIntConstant(module, "Red",      STF_Red);
    PyModule_AddIntConstant(module, "Green",    STF_Green);
    PyModule_AddIntConstant(module, "Yellow",   STF_Yellow);
    PyModule_AddIntConstant(module, "Blue",     STF_Blue);
    PyModule_AddIntConstant(module, "Magenta",  STF_Magenta);
    PyModule_AddIntConstant(module, "Cyan",     STF_Cyan);
    PyModule_AddIntConstant(module, "White",    STF_White);
    PyModule_AddIntConstant(module, "Default",  STF_Default);
}

PyMODINIT_FUNC PyInit_stf_py_module()
{
    PyType_Ready(&InputRecord_type);
    PyType_Ready(&Sprite_type);

    PyObject* m = PyModule_Create(&stf_py_module);

    Py_INCREF(&InputRecord_type);
    Py_INCREF(&Sprite_type);

    stf_py_exportDefs(m);

    PyModule_AddObject(m, "InputRecord", (PyObject*)&InputRecord_type);
    PyModule_AddObject(m, "Sprite",      (PyObject*)&Sprite_type);

    return m;
}
