//Gilles Cadet (December 2009)

#ifndef CYMO_OGRE_RENDERING_ENGINE_H
#define CYMO_OGRE_RENDERING_ENGINE_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreFrameListener.h"
//OGRE_END

#include "cymo_graphics.h"

#include "cymo_singleton.h"

#include <QMutex>

namespace Ogre
{
	class FrameEvent;
	class RenderWindow;
	class Root;
}

namespace CYMO
{

	class GameLogic;
	class GameModel;
	class OgreEventConverter;

	//OgreRenderingEngine
	class CYMO_GRAPHICS_API OgreRenderingEngine : public Singleton<OgreRenderingEngine>, public Ogre::FrameListener
	{
	public:
		bool initialise(GameModel *game_model, GameLogic *game_logic);
		bool render();
		void start();
		void stop();

	public:
		Ogre::RenderWindow *render_window() { return _render_window; }
		Ogre::Root *root() { return _root; }
		void hide_cursor();
		void show_cursor();

	protected: //overridden from Ogre::FrameListener
		bool frameStarted(const Ogre::FrameEvent& evt);
		bool frameRenderingQueued(const Ogre::FrameEvent& evt);
		bool frameEnded(const Ogre::FrameEvent& evt);

	private:
		OgreRenderingEngine();
		virtual ~OgreRenderingEngine();

	private:
		QMutex _log_mutex;
		Ogre::RenderWindow *_render_window;
		Ogre::Root *_root;
		GameLogic *_game_logic;
		GameModel *_game_model;
		OgreEventConverter *_event_converter;
		bool _started;

		friend void qtMessageHandler(QtMsgType type, const char* msg);
		friend class Singleton<OgreRenderingEngine>;
	};

}

#endif //CYMO_OGRE_RENDERING_ENGINE_H