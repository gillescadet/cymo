//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreConfigOptionMap.h"
#include "OgreLogManager.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreWindowEventUtilities.h"
//OGRE_END

#include "test_threaded_ogre.h"

#include "cymo_game_logic.h"
#include "cymo_ogre_event_converter.h"

#include <QMutex>
#include <QThread>
#include <QWaitCondition>

using namespace CYMO;

//OgreThread

class OgreThread : public QThread
{
public:
	static const int TARGET_FPS = 60;

public:
	OgreThread();
	~OgreThread();

public:
	bool create(Ogre::FrameListener *frame_listener);

protected: //overridden from Thread
	void run();

private:
	bool _initialise();
	bool _loop();
	bool _finalize();

private:
	volatile bool _must_stop;
	volatile bool _error;
	Ogre::RenderWindow *_render_window;
	Ogre::Root *_root;
	QMutex _start;
	QWaitCondition _wait;
	OgreEventConverter *_event_converter;
	GameLogic *_game_logic;
};

OgreThread::OgreThread() : 
_root(NULL),
_render_window(NULL),
_event_converter(NULL),
_game_logic(NULL)
{
}

OgreThread::~OgreThread()
{
}

bool OgreThread::create(Ogre::FrameListener *frame_listener)
{
	_must_stop = false;
	_error = false;
	_start.lock();	
	start();
	_wait.wait(&_start);
	if (!_error) {
		_root->addFrameListener(frame_listener);
		return true;
	}
	return false;
}

void OgreThread::run()
{
	if (!_initialise()) {
		_error = true;
		_wait.wakeOne();
		return;
	}
	_wait.wakeOne();
	_root->getRenderSystem()->_initRenderTargets();
	_root->clearEventTimes();
	while (!_must_stop) {
		if (!_loop())
			break;
		msleep(1);
	}
	if (!_finalize()) {
		_error = true;
		return;
	}
}

bool OgreThread::_initialise()
{	
	_root = new Ogre::Root("plugins.ini", "settings.ini", "cymo.log");
	//get render options initialisation
	if (!_root->restoreConfig() && !_root->showConfigDialog()) 
		return false;
	//root initialisation	
	_root->initialise(true, CYMO_PRODUCT);
	_render_window = _root->getAutoCreatedWindow();
	if (!_render_window)
		 return false;
	_event_converter = new OgreEventConverter();
	_game_logic = new GameLogic;
	_event_converter->start_relay_events(_render_window, _game_logic);
	return true;
}

bool OgreThread::_loop()
{
#if 0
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

bool OgreThread::_finalize()
{
	if (_game_logic)
		delete _game_logic;
	if (_event_converter) {
		_event_converter->stop_relay_events();
		delete _event_converter;
	}
	delete _root;
	return true;
}

//test_threaded_ogre

test_threaded_ogre::test_threaded_ogre(QWidget *parent, Qt::WFlags flags)
	: QMainWindow(parent, flags)
{
	connect(this, SIGNAL(external_log_added(const QString &)), this, SLOT(_log(const QString &)), Qt::QueuedConnection);
	ui.setupUi(this);	
}

test_threaded_ogre::~test_threaded_ogre()
{
	_log("Bye");	
}

void test_threaded_ogre::_log(const QString &text)
{
	ui.textEdit->append(text);
}

void test_threaded_ogre::on_createOgreButton_clicked()
{
	_log("Create Ogre Window");	
	_time.start();
	_last_time = 0;
	_frame_count = 0;
	_fps = 0;
	//create the root
	OgreThread *ogre_thread = new OgreThread;
	if (ogre_thread->create(this))
		_log("Ogre Window started in " + QString().number(_time.elapsed()) + " ms");
	startTimer(1000);
}

bool test_threaded_ogre::frameStarted(const Ogre::FrameEvent& evt)
{
	return true;
}
	
bool test_threaded_ogre::frameRenderingQueued(const Ogre::FrameEvent& evt)
{	
	_frame_count++;
	const int cur_time = _time.elapsed();
	if (cur_time - _last_time > 1000) {
		_fps = _frame_count * 1000 / (cur_time - _last_time);
		_last_time = cur_time;
		_frame_count = 0;
	}
	return true;
}

bool test_threaded_ogre::frameEnded(const Ogre::FrameEvent& evt)
{
	return true;
}

void test_threaded_ogre::timerEvent(QTimerEvent *event)
{
	_log(QString().number(_fps) + " Fps");
}

void test_threaded_ogre::external_log(const QString &log_message)
{
	emit external_log_added(log_message);
}
