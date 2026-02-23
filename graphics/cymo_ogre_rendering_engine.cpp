//Gilles Cadet (December 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreLogManager.h"
#include "OgreRenderSystem.h"
#include "OgreRenderWindow.h"
#include "OgreRoot.h"
#include "OgreWindowEventUtilities.h"
//OGRE_END

#include "cymo_ogre_rendering_engine.h"

#include "cymo_game_logic.h"
#include "cymo_game_model.h"
#include "cymo_ogre_event_converter.h"
#include "cymo_version.h"

#include <QtDebug>

using namespace CYMO;

template<>
OgreRenderingEngine *Singleton<OgreRenderingEngine>::_instance = NULL;

void CYMO::qtMessageHandler(QtMsgType type, const char* msg)
{	
	QMutexLocker _l(&OgreRenderingEngine::instance()->_log_mutex);
	Ogre::Log *log = Ogre::LogManager::getSingleton().getDefaultLog();
	switch (type)
	{
	case QtDebugMsg: log->logMessage(msg, Ogre::LML_NORMAL); break;
	case QtWarningMsg: log->logMessage(msg, Ogre::LML_NORMAL); break;
	case QtCriticalMsg: log->logMessage(msg, Ogre::LML_CRITICAL); break;
	case QtFatalMsg:
		log->logMessage(msg, Ogre::LML_CRITICAL);
		abort();
	}
}

OgreRenderingEngine::OgreRenderingEngine() : 
_render_window(NULL),
_root(NULL),
_game_logic(NULL),
_game_model(NULL),
_started(false)
{
}

OgreRenderingEngine::~OgreRenderingEngine()
{
	if (_event_converter)
		delete _event_converter;
	if (_root)
		delete _root;
}

bool OgreRenderingEngine::initialise(GameModel *game_model, GameLogic *game_logic)
{
	_root = new Ogre::Root("plugins.ini", "settings.ini", "cymo.log");
	qInstallMsgHandler(qtMessageHandler);
	//get render options initialisation
#ifdef NDEBUG
	if (!_root->restoreConfig() && !_root->showConfigDialog()) 
		return false;
#else
	if (!_root->showConfigDialog()) 
		return false;
#endif
	//root initialisation	
	_root->initialise(true, CYMO_PRODUCT);
	_render_window = _root->getAutoCreatedWindow();
	if (!_render_window)
		 return false;
	_game_model = game_model;
	_game_logic = game_logic;
	_event_converter = new OgreEventConverter();	
	return true;
}


bool OgreRenderingEngine::render()
{
#if 0
	Ogre::WindowEventUtilities::messagePump();
	_event_converter->capture();
	//Before
	_root->_fireFrameStarted();		
	//Render
	_render_window->update(false);
	//Processing
	_root->_fireFrameRenderingQueued();
	//Swap
	_render_window->swapBuffers(false);
	//After		
	_root->_fireFrameEnded();
	return true;
#elif 0
	_root->startRendering();
	return true;
#else
	Ogre::WindowEventUtilities::messagePump();
	_event_converter->capture();
	return _root->renderOneFrame();
#endif
}

bool OgreRenderingEngine::frameStarted(const Ogre::FrameEvent& evt)
{
#if 0
	static FILE *_f_pre = NULL;
	static float et = 0;
	if (!_f_pre) _f_pre = fopen("trace_pre.log", "wt");
	et += evt.timeSinceLastFrame;
	if (et >= 1) {
		fflush(_f_pre);
		et = 0;
	}
	fprintf(_f_pre, "%f\n", evt.timeSinceLastFrame);
#endif
	_game_model->pre_update((float)evt.timeSinceLastFrame);
	return true;
}

bool OgreRenderingEngine::frameRenderingQueued(const Ogre::FrameEvent& evt)
{
#if 0
	static FILE *_f_cur = NULL;
	static float et = 0;
	if (!_f_cur) _f_cur = fopen("trace_cur.log", "wt");
	if (et >= 1) {
		fflush(_f_cur);
		et = 0;
	}
	fprintf(_f_cur, "%f\n", evt.timeSinceLastFrame);
#endif
	_game_model->update((float)evt.timeSinceLastFrame);
	return true;
}

bool OgreRenderingEngine::frameEnded(const Ogre::FrameEvent& evt)
{
#if 0
	static FILE *_f_post = NULL;
	static float et = 0;
	if (!_f_post) _f_post = fopen("trace_post.log", "wt");
	if (et >= 1) {
		fflush(_f_post);
		et = 0;
	}
	fprintf(_f_post, "%f\n", evt.timeSinceLastFrame);
#endif
	_game_model->post_update((float)evt.timeSinceLastFrame);
	return true;
}

void OgreRenderingEngine::start()
{
	if (_started)
		return;	
	if (_event_converter)		
		_event_converter->start_relay_events(_render_window, _game_logic);
	_root->getRenderSystem()->_initRenderTargets();
	_root->clearEventTimes();
	_root->addFrameListener(this);
	_started = true;
}

void OgreRenderingEngine::stop()
{
	if (!_started)
		return;
	_root->removeFrameListener(this);
	if (_event_converter)		
		_event_converter->stop_relay_events();
	_started = false;
}

#ifdef Q_OS_WIN32

#include "windows.h"

static HCURSOR _mouse_cursor = NULL;

void OgreRenderingEngine::hide_cursor()
{
	HCURSOR mouse_cursor = SetCursor(NULL);
	if (mouse_cursor)
		_mouse_cursor = mouse_cursor;
}

void OgreRenderingEngine::show_cursor()
{
	if (_mouse_cursor)
		SetCursor(_mouse_cursor);
}

#else

void OgreRenderingEngine::hide_cursor()
{
	//not supported
}

void OgreRenderingEngine::show_cursor()
{
	//not supported
}

#endif