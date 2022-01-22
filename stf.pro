CONFIG -= qt
TEMPLATE = lib
DEFINES += STF_LIB
CONFIG += c++11

SOURCES += \
    animsprite.cpp \
    dbheader.cpp \
    fields.cpp \
    fieldsallocator.cpp \
    model.cpp \
    random.cpp \
    sprite.cpp \
    window.cpp \
    renderer.cpp \
    vec2d.cpp \
    vec2f.cpp \
    utils.cpp \

HEADERS += \
    animsprite.hpp \
    dbheader.hpp \
    fields.hpp \
    fieldsallocator.hpp \
    model.hpp \
    random.hpp \
    sprite.hpp \
    window.hpp \
    renderer.hpp \
    global.hpp \
    vec2d.hpp \
    vec2f.hpp \
    input.hpp \
    utils.hpp \
