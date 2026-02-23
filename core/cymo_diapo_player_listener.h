//Gilles Cadet (March 2010)

#ifndef CYMO_DIAPO_PLAYER_LISTENER_H
#define CYMO_DIAPO_PLAYER_LISTENER_H

#include "cymo_core.h"

namespace CYMO
{

	//DiapoPlayerListener
	class CYMO_CORE_API DiapoPlayerListener
	{
	public:
		virtual int get_new_image_level() { return -1; }
		virtual int get_new_sound_level() { return -1; }
	};

}

#endif //CYMO_DIAPO_PLAYER_LISTENER_H