#Gilles Cadet (October 2009)

TEMPLATE = app
TARGET = make_seek_table
DESTDIR = ../release
QT += xml
QT -= gui
CONFIG += release
INCLUDEPATH += ./GeneratedFiles \
    ./GeneratedFiles/release \
    . \
    ./../core
DEPENDPATH += .
LIBS += -L"../release" -lcore -lRakNet -logg -ltheora -lvorbis
MOC_DIR += ./GeneratedFiles/release
OBJECTS_DIR += release
UI_DIR += ./GeneratedFiles
RCC_DIR += ./GeneratedFiles

#Include file(s)
include(make_seek_table.pri)
