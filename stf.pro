CONFIG -= qt
TEMPLATE = lib
DEFINES += STF_LIB
CONFIG += c++11

SOURCES += \
    animsprite.cpp \
    sdb/vectorfields.cpp \
    smv/baseendview.cpp \
    smv/basegameview.cpp \
    smv/basemenuview.cpp \
    smv/basepausedgameview.cpp \
    smv/baseview.cpp \
    smv/event.cpp \
    smv/box.cpp \
    smv/imodel.cpp \
    sprite.cpp \
    time.cpp \
    window.cpp \
    renderer.cpp \
    vec2d.cpp \
    vec2f.cpp \
    utils.cpp \
    random.cpp \
    sdb/basefields.cpp \
    sdb/dbheader.cpp \
    sdb/fieldsallocator.cpp \
    sdb/model.cpp \
    sdb/numericfields.cpp \
    sdb/ptrfields.cpp \
    sdb/stackmodel.cpp \

HEADERS += \
    animsprite.hpp \
    sdb/vectorfields.hpp \
    smv/baseendview.hpp \
    smv/basegameview.hpp \
    smv/basemenuview.hpp \
    smv/basepausedgameview.hpp \
    smv/baseview.hpp \
    smv/event.hpp \
    random.hpp \
    smv/box.hpp \
    smv/imodel.hpp \
    smv/view.hpp \
    sprite.hpp \
    time.hpp \
    window.hpp \
    renderer.hpp \
    global.hpp \
    vec2d.hpp \
    vec2f.hpp \
    input.hpp \
    utils.hpp \
    sdb/basefields.hpp \
    sdb/dbheader.hpp \
    sdb/fields.hpp \
    sdb/fieldsallocator.hpp \
    sdb/model.hpp \
    sdb/numericfields.hpp \
    sdb/ptrfields.hpp \
    sdb/stackmodel.hpp \
