//Gilles Cadet (December 2009)

#include "cymo_game_engine.h"

#include "cymo_game_ui.h" 
#include "cymo_game_logic.h" 
#include "cymo_game_model.h" 
#include "cymo_ogre_rendering_engine.h"

#include <QApplication>

#define CYMO_GAME_ENGINE_SLEEP_MS_BY_FRAME	5

using namespace CYMO;

GameEngine::GameEngine() :
_rendering_engine(NULL),
_started(false)
{
}

GameEngine::~GameEngine()
{
	if (_started)
		stop();
}

bool GameEngine::start()
{
	if (_started)
		return true;
	_must_stop = false;
	_error = false;
	_mutex_start.lock();	
	//QThread::start(QThread::TimeCriticalPriority);
	QThread::start();
	_wait_condition.wait(&_mutex_start);
	if (!_error) {
		GameUI *game_ui = new_game_ui(); //game ui must be created and intialised (and live) in the main thread
		if (!game_ui || !game_ui->initialise())
			_error = true;	
	}
	_started = !_error;
	return _started;
}

bool GameEngine::stop()
{
	if (!_started)
		return true;
	_error = true;
	_must_stop = true;
	wait(5000);
	_started = _started;
	return _error;
}

void GameEngine::run()
{
	if (!_initialise()) {
		_error = true;
		_wait_condition.wakeOne();
		return;
	}
	_wait_condition.wakeOne();
	_rendering_engine->start();
	while (!_must_stop) {
		QApplication::processEvents();
		if (!_rendering_engine->render())
			break;
		msleep(CYMO_GAME_ENGINE_SLEEP_MS_BY_FRAME);
	}
	if (!_finalize()) {
		_error = true;
		return;
	}
	_error = false;
}

bool GameEngine::_initialise()
{	
	_rendering_engine = OgreRenderingEngine::create();
	GameModel *game_model = new_game_model();
	if (!game_model)
		return false;
	GameLogic *game_logic = new_game_logic();
	if (!game_logic)
		return false;
	if (!_rendering_engine->initialise(game_model, game_logic))
		return false;
	if (!game_model->initialise() || !game_logic->initialise())
		return false;	
	if (!initialise())
		return false;
	return true;
}

bool GameEngine::_finalize()
{
	if (!finalize())
		return false;
	return true;
}
