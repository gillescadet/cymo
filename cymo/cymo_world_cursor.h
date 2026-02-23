//Gilles Cadet (April 2010)

#ifndef CYMO_WORLD_CURSOR_MODE
#define CYMO_WORLD_CURSOR_MODE

#include "cymo_precompiler.h"

#include "cymo_visibility_service_interface.h"

namespace CYMO
{	

	enum WorldCursorMode
	{
		WCM_NONE,
		WCM_INFO,
		WCM_LOOK		
	};

	struct WorldCursor
	{
		QPoint info_mouse_pos;
		VisibilityHitPoint info_hit_point;
		WorldCursorMode mode;
	};

}

#endif //CYMO_WORLD_CURSOR_MODE