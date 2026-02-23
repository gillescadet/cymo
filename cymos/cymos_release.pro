#Gilles Cadet (October 2009)

TEMPLATE = app
TARGET = cymos
DESTDIR = ../release
QT -= gui
CONFIG += release link_prl
INCLUDEPATH += ./GeneratedFiles \
    ./GeneratedFiles/release \
    . \
    ./../core
DEPENDPATH += .
LIBS += -L"../release" -lcore -lRakNet
MOC_DIR += ./GeneratedFiles/release
OBJECTS_DIR += release
UI_DIR += ./GeneratedFiles
RCC_DIR += ./GeneratedFiles

#Include file(s)
include(cymos.pri)
