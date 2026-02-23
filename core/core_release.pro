#Gilles Cadet (September 2009)

TEMPLATE = lib
TARGET = core
DESTDIR = ../release
QT += xml
QT -= gui
CONFIG += release staticlib create_prl
INCLUDEPATH += ./GeneratedFiles \
    ./GeneratedFiles/release \
    /usr/local/include/raknet \
    . \
LIBS +=
DEPENDPATH += .
MOC_DIR += ./GeneratedFiles/release
OBJECTS_DIR += release
UI_DIR += ./GeneratedFiles
RCC_DIR += ./GeneratedFiles

#Include file(s)
include(core.pri)
