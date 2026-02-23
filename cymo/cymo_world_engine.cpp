//Gilles Cadet (December 2009)

#include "cymo_world_engine.h"

#include "cymo_world.h"
#include "cymo_world_ui.h"
#include "cymo_world_logic.h"

using namespace CYMO;

//WorldEngine

template <>
WorldEngine *Singleton<WorldEngine>::_instance = NULL;

WorldEngine::WorldEngine()
{
}

WorldEngine::~WorldEngine()
{
}

bool WorldEngine::initialise()
{
	return true;
}

bool WorldEngine::finalize()
{
	return true;
}

GameUI *WorldEngine::new_game_ui()
{
	return WorldUI::create();
}

GameModel *WorldEngine::new_game_model()
{
	return World::create();
}

GameLogic *WorldEngine::new_game_logic()
{
	return WorldLogic::create();
}