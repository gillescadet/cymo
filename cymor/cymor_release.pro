#Gilles Cadet (October 2009)

TEMPLATE = app
TARGET = cymor
DESTDIR = ../release
QT -= gui
QT += xml
CONFIG += release link_prl
INCLUDEPATH += ./GeneratedFiles \
    ./GeneratedFiles/release \
    . \
    ./../core
DEPENDPATH += .
LIBS += -L"../release" -lcore -lRakNet -lopenal -lspeex -lspeexdsp -logg -lvorbis -ltheora
MOC_DIR += ./GeneratedFiles/release
OBJECTS_DIR += release
UI_DIR += ./GeneratedFiles
RCC_DIR += ./GeneratedFiles

#Include file(s)
include(cymor.pri)
