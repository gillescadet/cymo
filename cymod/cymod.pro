#Gilles Cadet (October 2009)

TEMPLATE = app
TARGET = cymod
DESTDIR = ../debug
QT -= gui
CONFIG += debug
INCLUDEPATH += ./GeneratedFiles \
    ./GeneratedFiles/Debug \
    . \
    ./../core
DEPENDPATH += .
LIBS += -L"../debug" -lcore -logg -ltheora -lvorbis -lRakNet
MOC_DIR += ./GeneratedFiles/debug
OBJECTS_DIR += debug
UI_DIR += ./GeneratedFiles
RCC_DIR += ./GeneratedFiles

#Include file(s)
include(cymod.pri)
