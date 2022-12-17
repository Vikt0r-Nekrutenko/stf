from distutils.core import setup, Extension

module = Extension("stf_py_module")

setup(name="stf package", version="1.0", description="stf package", ext_modules=[module])
