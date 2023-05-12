CONFIG -= qt

TEMPLATE = lib
DEFINES += STF_LIB

CONFIG += c++11
INCLUDEPATH += \
    sdb \
#    C:/Users/NOTEBOOK/AppData/Local/Programs/Python/Python311/include \

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    core/stf_renderer.c \
    core/stf_sprites.c \
    core/stf_utils.c \
    logger.cpp \
    random.cpp \
    renderer.cpp \
    sdb/basefields.cpp \
    sdb/cache.cpp \
    sdb/chunk.cpp \
    sdb/chunkedmap.cpp \
    sdb/chunkrecord.cpp \
    sdb/dbheader.cpp \
    sdb/fieldsallocator.cpp \
    sdb/model.cpp \
    sdb/numericfields.cpp \
    sdb/ptrfields.cpp \
    sdb/stackmodel.cpp \
    sdb/vectorfields.cpp \
    smv/box.cpp \
    smv/event.cpp \
    smv/imodel.cpp \
    smv/iview.cpp \
    sprite.cpp \
    time.cpp \
    vec2d.cpp \
    vec2f.cpp \
    window.cpp

HEADERS += \
    core/stf_renderer.h \
    core/stf_sprites.h \
    core/stf_utils.h \
    global.hpp \
    logger.hpp \
    random.hpp \
    renderer.hpp \
    sdb/basefields.hpp \
    sdb/cache.hpp \
    sdb/chunk.hpp \
    sdb/chunkedmap.hpp \
    sdb/chunkrecord.hpp \
    sdb/dbheader.hpp \
    sdb/fields.hpp \
    sdb/fieldsallocator.hpp \
    sdb/model.hpp \
    sdb/numericfields.hpp \
    sdb/ptrfields.hpp \
    sdb/stackmodel.hpp \
    sdb/vectorfields.hpp \
    smv/box.hpp \
    smv/event.hpp \
    smv/imodel.hpp \
    smv/iview.hpp \
    sprite.hpp \
    time.hpp \
    vec2d.hpp \
    vec2f.hpp \
    window.hpp

DISTFILES += \
    core/py/*

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target
