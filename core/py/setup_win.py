from distutils.core import setup, Extension

module = Extension("stf_py_module",
    include_dirs=
    [
        "../",
        "../../",
    ],
    sources=
    [
        "../stf_renderer.c",
        "../stf_utils.c",
        "../stf_sprites.c",
        "stf_py_renderer.c",
        "stf_py_sprites.c",
        "stf_py_utils.c",
        "stf_py.c",
    ],
    extra_compile_args=
    [
        "/DSTF_LIB",
    ],
)

setup(name="stf package", version="1.0", description="stf package", ext_modules=[module])
