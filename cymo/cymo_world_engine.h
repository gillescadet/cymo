//Gilles Cadet (December 2009)

#ifndef CYMO_WORLD_GAME_ENGINE
#define CYMO_WORLD_GAME_ENGINE

#include "cymo_precompiler.h"

#include "cymo_game_engine.h"
#include "cymo_singleton.h"

namespace CYMO
{
	
	//WorldEngine
	class WorldEngine : public GameEngine, public Singleton<WorldEngine>
	{
	protected: //overridden from GameEngine
		bool initialise();
		bool finalize();
		GameUI *new_game_ui();
		GameModel *new_game_model();
		GameLogic *new_game_logic();

	private:
		WorldEngine();
		virtual ~WorldEngine();

		friend class Singleton<WorldEngine>;
	};

}


#endif //CYMO_WORLD_GAME_ENGINE