//!Gilles Cadet (July 2009)

#ifndef CYMO_WORLD_LOGIC_H
#define CYMO_WORLD_LOGIC_H

#include "cymo_precompiler.h"
#include "cymo_flight_manager.h"
#include "cymo_game_logic.h"
#include "cymo_icon.h"
#include "cymo_message_historic.h"
#include "cymo_net_group_id.h"
#include "cymo_singleton.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_world_cursor.h"
#include "cymo_world_interface.h"

#include "OgreRenderTarget.h"

#include <QSize>
#include <QPointF>
#include <QVector>

namespace CYMO
{

	class CameraLogic;
	class CameraLogicFly;
	class Checkpoint;
	class EventHandler;
	class Flight;	
	class Icon;
	class MessageComponent;
	class MessageHistoric;
	class MessengerComponent;
	class TitleScreen;
	class World;	
	class WidgetScreen;

	//GameWidget
	class WorldLogic : public GameLogic, public Singleton<WorldLogic>, public IconListener, public MessageHistoricController
	{
	protected:	//overriden from GameLogic
		void attach_logics();
		void detach_logics();
		void game_event(Event *event);
		bool initialise();		
		void update(Ogre::Camera &camera, float elapsed_time);

	protected: //overriden from GameLogic
		void close_event(QCloseEvent *close_event);
		void focus_event(QFocusEvent *focus_event);
		void key_event(QKeyEvent *key_event);
		void move_event(QMoveEvent *move_event);
		void mouse_event(QMouseEvent *mouse_event);
		void resize_event(QResizeEvent *resize_event);
		void wheel_event(QWheelEvent *wheel_event);

	protected: //overridden from QObject
		void timerEvent(QTimerEvent *event);

	protected: //overridden from IconListener
		void on_click(Icon *icon);

	protected: //overriden from MessageHistoricController
		void set_historic_index(int index);

	private:
		WorldLogic();
		virtual ~WorldLogic();

	private:		
		void _set_focus(Ogre::Entity *entity);
		void _do_layout(Ogre::Camera &camera);
		void _update_focus();
		void _update_icon_visibility();

	private:		
		World *_world;
		Ogre::Camera *_camera;
		QVector<CameraLogic *> _camera_logics;		
		int _current_camera_logic;
		CameraLogic *_last_camera_logic;
		Ogre::Entity *_focus_entity;
		bool _initialised;
		QPoint _window_pos;
		QSize _window_size;		
		const int _key_repeat_delay;
		const int _key_repeat_interval;
		int _key_repeat_time;
		QKeyEvent *_key_repeat_event;
		Icon *_arrow_icon;
		Ogre::SceneNode *_arrow_node;
		Icon *_info_icon;
		Ogre::SceneNode *_info_node;
		WorldCursor _target;		
		WorldCursor _cursor;
		int _info_time;
		float _quit_time;
		QVector<Icon *> _top_icons;
		EventHandler *_last_event_handler_in;
		bool _ghost_mode;		
		MessengerComponent *_messenger;
		bool _communication_open;
		NetGroupID _communication_group;
		QVector<MessageComponent *> _message_components;
		MessageHistoric *_historic;
		int _historic_index;
		float _historic_time;
		bool _first_group;
		float _icon_visibility_time;
		float _point_out_time;
		Ogre::Vector3 _last_look_position;
		bool _admin_mode;
		const char *_admin_word;
		int _admin_index;
		int _admin_len;
		Checkpoint *_current_checkpoint;
		Flight *_current_flight;
		FlightManager::Iterator _flight_iterator;
		CameraLogicFly *camera_fly;

		friend class Singleton<WorldLogic>;
		friend class World;
	};
}

#endif //CYMO_WORLD_LOGIC_H
