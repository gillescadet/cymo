//Gilles Cadet (December 2009)

#ifndef CYMO_OGRE_EVENT_CONVERTER_H
#define CYMO_OGRE_EVENT_CONVERTER_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreFrameListener.h"
#include "OgreRenderWindow.h"
#include "OgreWindowEventUtilities.h"
#include "OISMouse.h"
#include "OISKeyboard.h"
//OGRE_END

#include "cymo_graphics.h"

#include <QEvent>
#include <QHash>
#include <QObject>
#include <QPoint>
#include <QSize>
#include <QTime>

namespace CYMO
{
	
	//OgreEventConverter
	class CYMO_GRAPHICS_API OgreEventConverter : public OIS::MouseListener, public OIS::KeyListener, public Ogre::WindowEventListener
	{
	public:
		OgreEventConverter();
		virtual ~OgreEventConverter();

	public:
		void capture();
		bool start_relay_events(Ogre::RenderWindow *from_render_window, QObject *to_object);
		void stop_relay_events();

	protected: //overridden from OIS::MouseListener
		bool mouseMoved(const OIS::MouseEvent &arg);
		bool mousePressed(const OIS::MouseEvent &arg, OIS::MouseButtonID id);
		bool mouseReleased(const OIS::MouseEvent &arg, OIS::MouseButtonID id);

	protected: //overridden from OIS::KeyListener
		bool keyPressed(const OIS::KeyEvent &arg);
		bool keyReleased(const OIS::KeyEvent &arg);

	protected: //overridden from Ogre::WindowEventListener
		void windowMoved(Ogre::RenderWindow* rw);
		void windowResized(Ogre::RenderWindow* rw);
		bool windowClosing(Ogre::RenderWindow* rw);
		void windowClosed(Ogre::RenderWindow* rw);
		void windowFocusChange(Ogre::RenderWindow* rw);

	private:
		void _qt_key(QEvent::Type event_type, const OIS::KeyEvent &arg);
		void _qt_mouse(QEvent::Type event_type, const OIS::MouseEvent &arg, OIS::MouseButtonID id);
		void _prepare_keyboard();

	private:
		Ogre::RenderWindow *_from_render_window;
		OIS::InputManager *_input_manager;
		OIS::Keyboard *_keyboard;
		OIS::Mouse *_mouse;
		QObject *_to_object;
		QHash<OIS::KeyCode, Qt::Key> _key_codes;
		QTime _double_click_time;
		bool _double_click_check;
		QPoint _old_pos;
		QSize _old_size;
		bool _block_mouse_click;
		int _mouse_buttons;
	};

};

#endif //CYMO_OGRE_EVENT_CONVERTER_H