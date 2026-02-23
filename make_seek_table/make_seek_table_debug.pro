#Gilles Cadet (October 2009)

TEMPLATE = app
TARGET = make_seek_table
DESTDIR = ../debug
QT += xml
QT -= gui
CONFIG += debug
INCLUDEPATH += ./GeneratedFiles \
    ./GeneratedFiles/Debug \
    . \
    ./../core
DEPENDPATH += .
LIBS += -L"../debug" -lcore -lRakNet -logg -ltheora -lvorbis
MOC_DIR += ./GeneratedFiles/debug
OBJECTS_DIR += debug

UI_DIR += ./GeneratedFiles
RCC_DIR += ./GeneratedFiles

#Include file(s)
include(make_seek_table.pri)
