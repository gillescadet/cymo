#Gilles Cadet (October 2009)

TEMPLATE = app
TARGET = cymom
DESTDIR = ../debug
QT -= gui
CONFIG += debug link_prl
INCLUDEPATH += ./GeneratedFiles \
    ./GeneratedFiles/Debug \
    . \
    ./../core
DEPENDPATH += .
LIBS += -L"../debug" -lcore -lRakNet
MOC_DIR += ./GeneratedFiles/debug
OBJECTS_DIR += debug
UI_DIR += ./GeneratedFiles
RCC_DIR += ./GeneratedFiles

#Include file(s)
include(cymom.pri)
