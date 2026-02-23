//Gilles Cadet (August 2009)

#ifndef CYMO_PRECOMPILER_H
#define CYMO_PRECOMPILER_H

#include "cymo_core.h"
#include "cymo_graphics.h"

class QObject;
class QEvent;

extern bool qt_sendSpontaneousEvent(QObject *object, QEvent *event); //main.cpp

#endif

