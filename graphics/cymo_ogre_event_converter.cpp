//Gilles Cadet (December 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OISInputManager.h"
//OGRE_END

#include "cymo_ogre_event_converter.h"

#include <QCoreApplication>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QtDebug>

#define CYMO_OGRE_EVENT_CONVERTER_DOUBLE_CLICK_MAX_TIME 500

//#define DEBUG_CYMO_OGRE_EVENT_CONVERTER

using namespace CYMO;

//OgreOIS

OgreEventConverter::OgreEventConverter() : 
_from_render_window(NULL), 
_input_manager(NULL),
_to_object(NULL),
_keyboard(NULL),
_mouse(NULL),
_double_click_check(false),
_block_mouse_click(true),
_mouse_buttons(false)
{
}

OgreEventConverter::~OgreEventConverter()
{
}

void OgreEventConverter::capture()
{
	if (_input_manager) {
		_keyboard->capture();
		_mouse->capture();
	}
}

bool OgreEventConverter::start_relay_events(Ogre::RenderWindow *from_render_window, QObject *to_object)
{
	if (!_input_manager) {
		_from_render_window = from_render_window;
		_to_object = to_object;
		//Create input system        
        size_t windowHnd = 0;
		from_render_window->getCustomAttribute( "WINDOW", &windowHnd );
		OIS::ParamList paramList;    
        std::ostringstream windowHndStr;
        windowHndStr << (unsigned int) windowHnd;
		paramList.insert( std::make_pair( std::string( "WINDOW" ), windowHndStr.str() ) );
#if 1
#if defined OIS_WIN32_PLATFORM
		paramList.insert(std::make_pair(std::string("w32_mouse"), std::string("DISCL_FOREGROUND" )));
		paramList.insert(std::make_pair(std::string("w32_mouse"), std::string("DISCL_NONEXCLUSIVE")));
		paramList.insert(std::make_pair(std::string("w32_keyboard"), std::string("DISCL_FOREGROUND")));
		paramList.insert(std::make_pair(std::string("w32_keyboard"), std::string("DISCL_NONEXCLUSIVE")));
#elif defined OIS_LINUX_PLATFORM
		paramList.insert(std::make_pair(std::string("x11_mouse_grab"), std::string("false")));
		paramList.insert(std::make_pair(std::string("x11_mouse_hide"), std::string("false")));
		paramList.insert(std::make_pair(std::string("x11_keyboard_grab"), std::string("false")));
		paramList.insert(std::make_pair(std::string("XAutoRepeatOn"), std::string("true")));
#endif
#endif
        _input_manager = OIS::InputManager::createInputSystem(paramList);
		qDebug() << "OIS " + 
			QString().number(OIS_VERSION_MAJOR) + "." +
			QString().number(OIS_VERSION_MINOR) + "." + 
			QString().number(OIS_VERSION_PATCH) + " (" + 
			QString::fromStdString(_input_manager->getVersionName()) + ") "
			", " + QString::fromStdString(_input_manager->inputSystemName());
		//Create keyboard listener
		if (!_input_manager->getNumberOfDevices(OIS::OISKeyboard)) {
			qCritical() << "[OgreEventListener::start_relay_events] no keyboard";
			stop_relay_events();
			return false;
		}
		_keyboard = static_cast<OIS::Keyboard*>(_input_manager->createInputObject(OIS::OISKeyboard, true));
		_prepare_keyboard();		
		_keyboard->setEventCallback(this);
		//Create mouse listener
		if (!_input_manager->getNumberOfDevices(OIS::OISMouse)) {
			qCritical() << "[OgreEventListener::start_relay_events] no mouse";
			stop_relay_events();
			return false;
		}
		_mouse = static_cast<OIS::Mouse*>(_input_manager->createInputObject(OIS::OISMouse, true));
		_mouse->setEventCallback(this);
		//Set mouse region (if window resizes, we should alter this to reflect as well)
		unsigned int width, height, depth;
		int left, top;
		from_render_window->getMetrics(width, height, depth, left, top);	   
		const OIS::MouseState &mouseState = _mouse->getMouseState();
		mouseState.width  = width;
		mouseState.height = height;
		_old_pos = QPoint(left, top);
		_old_size = QSize(width, height);
		//windows events
		windowMoved(from_render_window);
		windowResized(from_render_window);
		Ogre::WindowEventUtilities::addWindowEventListener(from_render_window, this);
	}
	return true;
}

void OgreEventConverter::stop_relay_events()
{
	if (_input_manager) {
		if (_keyboard) {
			_input_manager->destroyInputObject(_keyboard);
			_keyboard = NULL;
		}
		if (_mouse) {
			_input_manager->destroyInputObject(_mouse);
			_mouse = NULL;
		}
		OIS::InputManager::destroyInputSystem(_input_manager);
		_input_manager = NULL;
		_from_render_window = NULL;
		_to_object = NULL;
	}
}

void OgreEventConverter::_qt_mouse(QEvent::Type event_type, const OIS::MouseEvent &arg, OIS::MouseButtonID id)
{
	Qt::KeyboardModifiers qt_modifiers = 
		(_keyboard->isModifierDown(OIS::Keyboard::Shift) ? Qt::ShiftModifier : 0) |
		(_keyboard->isModifierDown(OIS::Keyboard::Ctrl) ? Qt::ControlModifier : 0) |
		(_keyboard->isModifierDown(OIS::Keyboard::Alt) ? Qt::AltModifier : 0);
	Qt::MouseButton qt_mb = Qt::NoButton;
	if (id >= 0)
		qt_mb = ((Qt::MouseButton)(1 << id));
	//QMouseEvent mouse_event(event_type, QPoint(arg.state.X.abs, arg.state.Y.abs), qt_mb, (Qt::MouseButtons)arg.state.buttons, qt_modifiers);
	QMouseEvent mouse_event(event_type, QPoint(arg.state.X.abs, arg.state.Y.abs), qt_mb, (Qt::MouseButtons)_mouse_buttons, qt_modifiers);
	QCoreApplication::sendEvent(_to_object, &mouse_event);
}

bool OgreEventConverter::mouseMoved(const OIS::MouseEvent &arg)
{
	_double_click_check = false;
	_block_mouse_click = false;
	if (arg.state.X.rel || arg.state.Y.rel) {
#ifdef DEBUG_CYMO_OGRE_EVENT_CONVERTER
		qDebug() << "[OgreEventConverter::mouseMoved] mouve move " + qNum(_mouse_buttons) + "(" + qNum(-1) + ")" + 
			", abs " + qNum(arg.state.X.abs) + ", " + qNum(arg.state.Y.abs) + 
			", rel " + qNum(arg.state.X.rel) + ", " + qNum(arg.state.Y.rel);
#endif
		_qt_mouse(QEvent::MouseMove, arg, (OIS::MouseButtonID)-1);
	}
	if (arg.state.Z.rel) {
		Qt::KeyboardModifiers qt_modifiers = 
		(_keyboard->isModifierDown(OIS::Keyboard::Shift) ? Qt::ShiftModifier : 0) |
		(_keyboard->isModifierDown(OIS::Keyboard::Ctrl) ? Qt::ControlModifier : 0) |
		(_keyboard->isModifierDown(OIS::Keyboard::Alt) ? Qt::AltModifier : 0);
		//QWheelEvent wheel_event(QPoint(arg.state.X.abs, arg.state.Y.abs), arg.state.Z.rel, (Qt::MouseButtons)arg.state.buttons, qt_modifiers);
		QWheelEvent wheel_event(QPoint(arg.state.X.abs, arg.state.Y.abs), arg.state.Z.rel, (Qt::MouseButtons)_mouse_buttons, qt_modifiers);
		QCoreApplication::sendEvent(_to_object, &wheel_event);
	}
	return true;
}

bool OgreEventConverter::mousePressed(const OIS::MouseEvent &arg, OIS::MouseButtonID id)
{		
#ifdef DEBUG_CYMO_OGRE_EVENT_CONVERTER
	qDebug() << "[OgreEventConverter::mousePressed] mouve pressed " + qNum(_mouse_buttons) + "(" + qNum(id) + ")" + 
		", abs " + qNum(arg.state.X.abs) + ", " + qNum(arg.state.Y.abs) + 
		", rel " + qNum(arg.state.X.rel) + ", " + qNum(arg.state.Y.rel);
#endif
	if (_block_mouse_click)
		return true;
	_mouse_buttons |= 1 << id;
	_qt_mouse(QEvent::MouseButtonPress, arg, id);
	if (id == OIS::MB_Left) {
		if (_double_click_check && _double_click_time.elapsed() < CYMO_OGRE_EVENT_CONVERTER_DOUBLE_CLICK_MAX_TIME) {
			_qt_mouse(QEvent::MouseButtonDblClick, arg, id);
			_double_click_check = false;
		}
		else
			_double_click_check = true;
	}
	return true;
}

bool OgreEventConverter::mouseReleased(const OIS::MouseEvent &arg, OIS::MouseButtonID id)
{
#ifdef DEBUG_CYMO_OGRE_EVENT_CONVERTER
	qDebug() << "[OgreEventConverter::mouseReleased] mouve released " + qNum(_mouse_buttons) + "(" + qNum(id) + ")" + 
		", abs " + qNum(arg.state.X.abs) + ", " + qNum(arg.state.Y.abs) + 
		", rel " + qNum(arg.state.X.rel) + ", " + qNum(arg.state.Y.rel);
#endif
	if (_block_mouse_click)
		return true;
	_mouse_buttons &= ~(1 << id);
	if (_double_click_check && id == OIS::MB_Left)
		_double_click_time.start();
	_qt_mouse(QEvent::MouseButtonRelease, arg, id);
	return true;
}		

void OgreEventConverter::_qt_key(QEvent::Type event_type, const OIS::KeyEvent &arg)
{
	Qt::Key qt_key = _key_codes.value(arg.key, Qt::Key_unknown);
	Qt::KeyboardModifiers qt_modifiers = 
		(_keyboard->isModifierDown(OIS::Keyboard::Shift) ? Qt::ShiftModifier : 0) |
		(_keyboard->isModifierDown(OIS::Keyboard::Ctrl) ? Qt::ControlModifier : 0) |
		(_keyboard->isModifierDown(OIS::Keyboard::Alt) ? Qt::AltModifier : 0) |
		(qt_key & Qt::KeyboardModifierMask);
	qt_key = (Qt::Key)((int)qt_key & ~Qt::KeyboardModifierMask);
	QString qt_text(QChar(arg.text));
	QKeyEvent key_event(event_type, qt_key, qt_modifiers, qt_text, false, 1);
	QCoreApplication::sendEvent(_to_object, &key_event);
}

bool OgreEventConverter::keyPressed(const OIS::KeyEvent &arg)
{
	_qt_key(QEvent::KeyPress, arg);	
	return true;
}

bool OgreEventConverter::keyReleased(const OIS::KeyEvent &arg)
{
	_qt_key(QEvent::KeyRelease, arg);
	return true;
}

void OgreEventConverter::windowMoved(Ogre::RenderWindow* rw)
{
	if (rw != _from_render_window)
		return;
	unsigned int width, height, depth;
	int left, top;
	_from_render_window->getMetrics(width, height, depth, left, top);	   
	QPoint new_pos(left, top);
	QMoveEvent move_event(new_pos, _old_pos); 
	QCoreApplication::sendEvent(_to_object, &move_event);
	_old_pos = new_pos;
}

void OgreEventConverter::windowResized(Ogre::RenderWindow* rw)
{
	if (rw != _from_render_window)
		return;
	unsigned int width, height, depth;
	int left, top;
	_from_render_window->getMetrics(width, height, depth, left, top);	   
	if (_mouse) {
		const OIS::MouseState &mouseState = _mouse->getMouseState();
		mouseState.width  = width;
		mouseState.height = height;
	}
	QSize new_size(width, height);
	QResizeEvent resize_event(new_size, _old_size); 
	QCoreApplication::sendEvent(_to_object, &resize_event);
	_old_size = new_size;
}

bool OgreEventConverter::windowClosing(Ogre::RenderWindow* rw)
{
	if (rw != _from_render_window)
		return true;
	return true;
}

void OgreEventConverter::windowClosed(Ogre::RenderWindow* rw)
{
	if (rw != _from_render_window)
		return;
	QCoreApplication::sendEvent(_to_object, &QCloseEvent());
}

void OgreEventConverter::windowFocusChange(Ogre::RenderWindow* rw)
{
	if (rw != _from_render_window)
		return;		
#if 1
#ifdef DEBUG_CYMO_OGRE_EVENT_CONVERTER
	if (rw->isActive())
		qDebug() << "[OgreEventConverter::windowFocusChange] focus IN";
	else
		qDebug() << "[OgreEventConverter::windowFocusChange] focus OUT";
#endif
	QFocusEvent focus_event(rw->isActive() ? QEvent::FocusIn : QEvent::FocusOut);
	QCoreApplication::sendEvent(_to_object, &focus_event);
	_block_mouse_click = true;
	_mouse_buttons = 0;
#endif
	//keep active to continue the refresh while using other (QT) windows
	rw->setActive(true);
}

void OgreEventConverter::_prepare_keyboard()
{
	//key codes
	_key_codes.insert(OIS::KC_UNASSIGNED,		Qt::Key_unknown);
	_key_codes.insert(OIS::KC_ESCAPE,			Qt::Key_Escape);
	_key_codes.insert(OIS::KC_1,				Qt::Key_1);
	_key_codes.insert(OIS::KC_2,				Qt::Key_2);
	_key_codes.insert(OIS::KC_3,				Qt::Key_3);
	_key_codes.insert(OIS::KC_4,				Qt::Key_4);
	_key_codes.insert(OIS::KC_5,				Qt::Key_5);
	_key_codes.insert(OIS::KC_6,				Qt::Key_6);
	_key_codes.insert(OIS::KC_7,				Qt::Key_7);
	_key_codes.insert(OIS::KC_8,				Qt::Key_8);
	_key_codes.insert(OIS::KC_9,				Qt::Key_9);
	_key_codes.insert(OIS::KC_0,				Qt::Key_0);
	_key_codes.insert(OIS::KC_MINUS,			Qt::Key_Minus);
	_key_codes.insert(OIS::KC_EQUALS,			Qt::Key_Equal);
	_key_codes.insert(OIS::KC_BACK,				Qt::Key_Backspace);
	_key_codes.insert(OIS::KC_TAB,				Qt::Key_Tab);
	_key_codes.insert(OIS::KC_Q,				Qt::Key_Q);
	_key_codes.insert(OIS::KC_W,				Qt::Key_W);
	_key_codes.insert(OIS::KC_E,				Qt::Key_E);
	_key_codes.insert(OIS::KC_R,				Qt::Key_R);
	_key_codes.insert(OIS::KC_T,				Qt::Key_T);
	_key_codes.insert(OIS::KC_Y,				Qt::Key_Y);
	_key_codes.insert(OIS::KC_U,				Qt::Key_U);
	_key_codes.insert(OIS::KC_I,				Qt::Key_I);
	_key_codes.insert(OIS::KC_O,				Qt::Key_O);
	_key_codes.insert(OIS::KC_P,				Qt::Key_P);
	_key_codes.insert(OIS::KC_LBRACKET,			Qt::Key_BracketLeft);
	_key_codes.insert(OIS::KC_RBRACKET,			Qt::Key_BracketRight);
	_key_codes.insert(OIS::KC_RETURN,			Qt::Key_Return);
	_key_codes.insert(OIS::KC_LCONTROL,			Qt::Key_Control);
	_key_codes.insert(OIS::KC_A,				Qt::Key_A);
	_key_codes.insert(OIS::KC_S,				Qt::Key_S);
	_key_codes.insert(OIS::KC_D,				Qt::Key_D);
	_key_codes.insert(OIS::KC_F,				Qt::Key_F);
	_key_codes.insert(OIS::KC_G,				Qt::Key_G);
	_key_codes.insert(OIS::KC_H,				Qt::Key_H);
	_key_codes.insert(OIS::KC_J,				Qt::Key_J);
	_key_codes.insert(OIS::KC_K,				Qt::Key_K);
	_key_codes.insert(OIS::KC_L,				Qt::Key_L);
	_key_codes.insert(OIS::KC_SEMICOLON,		Qt::Key_Semicolon);
	_key_codes.insert(OIS::KC_APOSTROPHE,		Qt::Key_Apostrophe);
	_key_codes.insert(OIS::KC_GRAVE,			Qt::Key_QuoteLeft); //Approx
	_key_codes.insert(OIS::KC_LSHIFT,			Qt::Key_Shift);
	_key_codes.insert(OIS::KC_BACKSLASH,		Qt::Key_Backslash);
	_key_codes.insert(OIS::KC_Z,				Qt::Key_Z);
	_key_codes.insert(OIS::KC_X,				Qt::Key_X);
	_key_codes.insert(OIS::KC_C,				Qt::Key_C);
	_key_codes.insert(OIS::KC_V,				Qt::Key_V);
	_key_codes.insert(OIS::KC_B,				Qt::Key_B);
	_key_codes.insert(OIS::KC_N,				Qt::Key_N);
	_key_codes.insert(OIS::KC_M,				Qt::Key_M);
	_key_codes.insert(OIS::KC_COMMA,			Qt::Key_Comma);
	_key_codes.insert(OIS::KC_PERIOD,			Qt::Key_Period);
	_key_codes.insert(OIS::KC_SLASH,			Qt::Key_Slash);
	_key_codes.insert(OIS::KC_RSHIFT,			Qt::Key_Shift); //Approx
	_key_codes.insert(OIS::KC_MULTIPLY,			(Qt::Key)(Qt::Key_Asterisk | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_LMENU,			Qt::Key_Alt); //Approx
	_key_codes.insert(OIS::KC_SPACE,			Qt::Key_Space);
	_key_codes.insert(OIS::KC_CAPITAL,			Qt::Key_CapsLock);
	_key_codes.insert(OIS::KC_F1,				Qt::Key_F1);
	_key_codes.insert(OIS::KC_F2,				Qt::Key_F2);
	_key_codes.insert(OIS::KC_F3,				Qt::Key_F3);
	_key_codes.insert(OIS::KC_F4,				Qt::Key_F4);
	_key_codes.insert(OIS::KC_F5,				Qt::Key_F5);
	_key_codes.insert(OIS::KC_F6,				Qt::Key_F6);
	_key_codes.insert(OIS::KC_F7,				Qt::Key_F7);
	_key_codes.insert(OIS::KC_F8,				Qt::Key_F8);
	_key_codes.insert(OIS::KC_F9,				Qt::Key_F9);
	_key_codes.insert(OIS::KC_F10,				Qt::Key_F10);
	_key_codes.insert(OIS::KC_NUMLOCK,			(Qt::Key)(Qt::Key_NumLock | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_SCROLL,			Qt::Key_ScrollLock);
	_key_codes.insert(OIS::KC_NUMPAD7,			(Qt::Key)(Qt::Key_7 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_NUMPAD8,			(Qt::Key)(Qt::Key_8 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_NUMPAD9,			(Qt::Key)(Qt::Key_9 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_SUBTRACT,			(Qt::Key)(Qt::Key_Minus | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_NUMPAD4,			(Qt::Key)(Qt::Key_4 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_NUMPAD5,			(Qt::Key)(Qt::Key_5 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_NUMPAD6,			(Qt::Key)(Qt::Key_6 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_ADD,				(Qt::Key)(Qt::Key_Plus | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_NUMPAD1,			(Qt::Key)(Qt::Key_1 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_NUMPAD2,			(Qt::Key)(Qt::Key_2 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_NUMPAD3,			(Qt::Key)(Qt::Key_3 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_NUMPAD0,			(Qt::Key)(Qt::Key_0 | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_DECIMAL,			(Qt::Key)(Qt::Key_Period | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_OEM_102,			Qt::Key_unknown); //Unknwon
	_key_codes.insert(OIS::KC_F11,				Qt::Key_F11);
	_key_codes.insert(OIS::KC_F12,				Qt::Key_F12);
	_key_codes.insert(OIS::KC_F13,				Qt::Key_F13);
	_key_codes.insert(OIS::KC_F14,				Qt::Key_F14);
	_key_codes.insert(OIS::KC_F15,				Qt::Key_F15);
	_key_codes.insert(OIS::KC_KANA,				Qt::Key_Katakana); //Approx
	_key_codes.insert(OIS::KC_ABNT_C1,			Qt::Key_unknown); //Unknwon
	_key_codes.insert(OIS::KC_CONVERT,			Qt::Key_unknown); //Unknwon
	_key_codes.insert(OIS::KC_NOCONVERT,		Qt::Key_unknown); //Unknwon
	_key_codes.insert(OIS::KC_YEN,				Qt::Key_yen);
	_key_codes.insert(OIS::KC_ABNT_C2,			Qt::Key_unknown); //Unknwon
	_key_codes.insert(OIS::KC_NUMPADEQUALS,		(Qt::Key)(Qt::Key_Equal | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_PREVTRACK,		Qt::Key_MediaPrevious);
	_key_codes.insert(OIS::KC_AT,				Qt::Key_At);
	_key_codes.insert(OIS::KC_COLON,			Qt::Key_Colon);
	_key_codes.insert(OIS::KC_UNDERLINE,		Qt::Key_Underscore);
	_key_codes.insert(OIS::KC_KANJI,			Qt::Key_Kanji);
	_key_codes.insert(OIS::KC_STOP,				Qt::Key_Stop);
	_key_codes.insert(OIS::KC_AX,				Qt::Key_unknown); //Unknwon
	_key_codes.insert(OIS::KC_UNLABELED,		Qt::Key_unknown); //Unknwon
	_key_codes.insert(OIS::KC_NEXTTRACK,		Qt::Key_MediaNext);
	_key_codes.insert(OIS::KC_NUMPADENTER,		(Qt::Key)(Qt::Key_Enter | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_RCONTROL,			Qt::Key_Control);
	_key_codes.insert(OIS::KC_MUTE,				Qt::Key_VolumeMute);
	_key_codes.insert(OIS::KC_CALCULATOR,		Qt::Key_Calculator);
	_key_codes.insert(OIS::KC_PLAYPAUSE,		Qt::Key_MediaPlay);
	_key_codes.insert(OIS::KC_MEDIASTOP,		Qt::Key_MediaStop);
	_key_codes.insert(OIS::KC_VOLUMEDOWN,		Qt::Key_VolumeDown);
	_key_codes.insert(OIS::KC_VOLUMEUP,			Qt::Key_VolumeUp);
	_key_codes.insert(OIS::KC_WEBHOME,			Qt::Key_HomePage);
	_key_codes.insert(OIS::KC_NUMPADCOMMA,		(Qt::Key)(Qt::Key_Period | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_DIVIDE,			(Qt::Key)(Qt::Key_Slash | Qt::KeypadModifier));
	_key_codes.insert(OIS::KC_SYSRQ,			Qt::Key_SysReq);
	_key_codes.insert(OIS::KC_RMENU,			Qt::Key_Menu); //Approx
	_key_codes.insert(OIS::KC_PAUSE,			Qt::Key_Pause);
	_key_codes.insert(OIS::KC_HOME,				Qt::Key_Home);
	_key_codes.insert(OIS::KC_UP,				Qt::Key_Up);
	_key_codes.insert(OIS::KC_PGUP,				Qt::Key_PageUp);
	_key_codes.insert(OIS::KC_LEFT,				Qt::Key_Left);
	_key_codes.insert(OIS::KC_RIGHT,			Qt::Key_Right);
	_key_codes.insert(OIS::KC_END,				Qt::Key_End);
	_key_codes.insert(OIS::KC_DOWN,				Qt::Key_Down);
	_key_codes.insert(OIS::KC_PGDOWN,			Qt::Key_PageDown);
	_key_codes.insert(OIS::KC_INSERT,			Qt::Key_Insert);
	_key_codes.insert(OIS::KC_DELETE,			Qt::Key_Delete);
	_key_codes.insert(OIS::KC_LWIN,				Qt::Key_Meta);
	_key_codes.insert(OIS::KC_RWIN,				Qt::Key_Meta); //Approx
	_key_codes.insert(OIS::KC_APPS,				Qt::Key_ApplicationLeft);
	_key_codes.insert(OIS::KC_POWER,			Qt::Key_PowerDown);
	_key_codes.insert(OIS::KC_SLEEP,			Qt::Key_Sleep);
	_key_codes.insert(OIS::KC_WAKE,				Qt::Key_WakeUp);
	_key_codes.insert(OIS::KC_WEBSEARCH,		Qt::Key_Search);
	_key_codes.insert(OIS::KC_WEBFAVORITES,		Qt::Key_Favorites);
	_key_codes.insert(OIS::KC_WEBREFRESH,		Qt::Key_Refresh);
	_key_codes.insert(OIS::KC_WEBSTOP,			Qt::Key_Stop);
	_key_codes.insert(OIS::KC_WEBFORWARD,		Qt::Key_Forward);
	_key_codes.insert(OIS::KC_WEBBACK,			Qt::Key_Back);
	_key_codes.insert(OIS::KC_MYCOMPUTER,		Qt::Key_OfficeHome);
	_key_codes.insert(OIS::KC_MAIL,				Qt::Key_LaunchMail);
	_key_codes.insert(OIS::KC_MEDIASELECT,		Qt::Key_LaunchMedia);
}