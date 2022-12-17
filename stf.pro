CONFIG -= qt

TEMPLATE = lib
DEFINES += STF_LIB

CONFIG += c++11
INCLUDEPATH += \
    sdb \
    C:/Users/NOTEBOOK/AppData/Local/Programs/Python/Python311/include \

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    core/py/stf_py_sprites.c \
    core/py/stf_py_utils.c \
    core/stf_renderer.c \
    core/stf_sprites.c \
    core/stf_utils.c \
    smv/*.cpp \
    sdb/*.cpp \
    *.cpp \

HEADERS += \
    core/py/stf_py_sprites.h \
    core/py/stf_py_utils.h \
    core/stf_renderer.h \
    core/stf_sprites.h \
    core/stf_utils.h \
    smv/*.hpp \
    sdb/*.hpp \
    *.hpp \

DISTFILES += \
    core/py/*

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target
