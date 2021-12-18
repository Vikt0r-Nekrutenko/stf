CONFIG -= qt
TEMPLATE = lib
DEFINES += STF_LIB
CONFIG += c++11

SOURCES += \
    random.cpp \
    window.cpp \
    renderer.cpp \
    vec2d.cpp \
    vec2f.cpp \
    utils.cpp \

HEADERS += \
    random.hpp \
    window.hpp \
    renderer.hpp \
    global.hpp \
    vec2d.hpp \
    vec2f.hpp \
    input.hpp \
    utils.hpp \
