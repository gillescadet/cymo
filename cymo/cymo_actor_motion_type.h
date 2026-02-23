//Gilles Cadet (March 2010)

#ifndef CYMO_ACTOR_MOTION_TYPE_H
#define CYMO_ACTOR_MOTION_TYPE_H

#include "cymo_precompiler.h"

namespace CYMO
{

	//ActorMotionType
	enum ActorMotionType
	{
		AMT_CHILD		= 1<<0,		
		AMT_IDLE		= 1<<1,
		AMT_MOVE_BACK	= 1<<2,
		AMT_MOVE_LEFT	= 1<<3,
		AMT_MOVE_RIGHT	= 1<<4,
		AMT_SIT			= 1<<5,
		AMT_SIT_IDLE	= 1<<6,
		AMT_WALK		= 1<<7
	};

}

#endif //CYMO_ACTOR_MOTION_TYPE_H