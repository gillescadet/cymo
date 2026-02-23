#Gilles Cadet (October 2009)

TEMPLATE = app
TARGET = cymor
DESTDIR = ../debug
QT -= gui
QT += xml
CONFIG += debug link_prl
INCLUDEPATH += ./GeneratedFiles \
    ./GeneratedFiles/Debug \
    . \
    ./../core
DEPENDPATH += .
LIBS += -L"../debug" -lcore -lRakNet -lopenal -lspeex -lspeexdsp -logg -lvorbis -ltheora
MOC_DIR += ./GeneratedFiles/debug
OBJECTS_DIR += debug
UI_DIR += ./GeneratedFiles
RCC_DIR += ./GeneratedFiles

#Include file(s)
include(cymor.pri)
