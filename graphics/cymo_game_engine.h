//Gilles Cadet (December 2009)

#ifndef CYMO_GAME_ENGINE_H
#define CYMO_GAME_ENGINE_H

#include "cymo_graphics.h"

#include <QMutex>
#include <QThread>
#include <QWaitCondition>

namespace CYMO
{

	class GameUI;
	class GameLogic;
	class GameModel;
	class OgreRenderingEngine;

	//GameEngine
	class CYMO_GRAPHICS_API GameEngine : public QThread
	{
	public:
		static const int TARGET_FPS = 60;	

	public:
		bool start();
		bool stop();

	protected: //overridden from Thread
		void run();

	protected:
		virtual bool initialise() { return true; }
		virtual bool finalize() { return true; }
		virtual GameUI *new_game_ui() { return NULL; }
		virtual GameModel *new_game_model() { return NULL; }
		virtual GameLogic *new_game_logic() { return NULL; }

	protected:
		GameEngine();
		virtual ~GameEngine();

	private:
		void _clear();
		bool _initialise();
		bool _finalize();

	private:
		volatile bool _must_stop;
		volatile bool _error;		
		bool _started;
		QMutex _mutex_start;
		QWaitCondition _wait_condition;
		OgreRenderingEngine *_rendering_engine;
	};

}

#endif //CYMO_GAME_ENGINE_H