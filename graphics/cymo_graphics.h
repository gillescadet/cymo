//Gilles Cadet (December 2009)

#ifndef CYMO_GRAPHICS_H
#define CYMO_GRAPHICS_H

#include "cymo_core.h"

#if defined(Q_OS_WIN)
#	if defined(GRAPHICS_LIB)
#		define CYMO_GRAPHICS_API _declspec(dllexport)
#	else
#		define CYMO_GRAPHICS_API _declspec(dllimport)
#	endif
#else
#	define CYMO_GRAPHICS_API
#endif

#endif //CYMO_CORE_H
