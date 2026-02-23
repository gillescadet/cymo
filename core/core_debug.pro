#Gilles Cadet (September 2009)

TEMPLATE = lib
TARGET = core
DESTDIR = ../debug
QT += xml
QT -= gui
CONFIG += debug staticlib create_prl
INCLUDEPATH += ./GeneratedFiles \
    ./GeneratedFiles/debug \
    /usr/local/include/raknet \
    . \
LIBS +=
DEPENDPATH += .
MOC_DIR += ./GeneratedFiles/debug
OBJECTS_DIR += debug
UI_DIR += ./GeneratedFiles
RCC_DIR += ./GeneratedFiles

#Include file(s)
include(core.pri)
