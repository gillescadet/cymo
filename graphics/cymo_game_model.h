//Gilles Cadet (December 2009)

#ifndef CYMO_GAME_MODEL_H
#define CYMO_GAME_MODEL_H

#include "cymo_graphics.h"

namespace CYMO
{

	//GameModel	
	class CYMO_GRAPHICS_API GameModel
	{
	public:
		GameModel() {}
		virtual ~GameModel() {}

	protected:
		virtual bool initialise() = 0;

	public:
		virtual void pre_update(float elapsed_time) {};
		virtual void update(float elapsed_time) = 0;
		virtual void post_update(float elapsed_time) {};

		friend class GameEngine;
	};

}

#endif //CYMO_GAME_MODEL_H