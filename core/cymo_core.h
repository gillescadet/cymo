//Gilles Cadet (August 2009)

#ifndef CYMO_CORE_H
#define CYMO_CORE_H

#include <QtCore/qglobal.h>

#if defined(Q_OS_WIN)
#	if defined(CORE_LIB)
#		define CYMO_CORE_API _declspec(dllexport)
#	else
#		define CYMO_CORE_API _declspec(dllimport)
#	endif
#else
#	define CYMO_CORE_API
#endif

//useful macros
#if !defined(Q_CC_MSVC)
#   define __min(A,B) ((A)<(B)) ? (A) : (B)
#   define __max(A,B) ((A)<(B)) ? (B) : (A)
#endif

#define qNum(STR)	QString().number(STR)
#define sys			System::instance()

#endif //CYMO_CORE_H
