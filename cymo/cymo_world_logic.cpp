//!Gilles Cadet (July 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreMeshManager.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_BEGIN

#include "cymo_world_logic.h"

#include "cymo_actor.h"
#include "cymo_actor_service_interface.h"
#include "cymo_camera_logic_walk.h"
#include "cymo_camera_logic_fly.h"
#include "cymo_camera_logic_follow.h"
#include "cymo_camera_logic_head.h"
#include "cymo_chat_service_interface.h"
#include "cymo_checkpoint.h"
#include "cymo_event.h"
#include "cymo_event_handler.h"
#include "cymo_flight.h"
#include "cymo_flight_manager.h"
#include "cymo_ground_service_interface.h"
#include "cymo_group_service_interface.h"
#include "cymo_icon.h"
#include "cymo_icon_manager.h"
#include "cymo_message_component.h"
#include "cymo_messenger_component.h"
#include "cymo_net_group.h"
#include "cymo_ogre_ray_tracer.h"
#include "cymo_ogre_rendering_engine.h"
#include "cymo_float_event.h"
#include "cymo_node_template_manager.h"   
#include "cymo_screen_service_interface.h"
#include "cymo_system.h"
#include "cymo_title_screen.h"
#include "cymo_top_icon.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_voice_service_interface.h"
#include "cymo_widget_screen.h"
#include "cymo_world.h"
#include "cymo_world_cursor.h"
#include "cymo_zone.h"
#include "cymo_zone_manager.h"

#include <QApplication>
#include <QEvent>
#include <QKeyEvent>
#include <QtDebug>

#define CYMO_WORLD_LOGIC_CURSOR_MODE_INFO_DURATION		2.0f
#define CYMO_WORLD_LOGIC_QUIT_DURATION					2.0f
#define CYMO_WORLD_LOGIC_LOOK_TO_POINT_OUT_DURATION		2.5f
#define CYMO_WORLD_LOGIC_ARROW_ICON_HEIGHT				1.00f
#define CYMO_WORLD_LOGIC_INFO_ICON_HEIGHT				0.10f
#define CYMO_WORLD_LOGIC_TOP_ICON_HEIGHT				0.075f
#define CYMO_WORLD_LOGIC_TOP_ICON_MARGIN				0.075f
#define CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX				"_top"
#define CYMO_WORLD_LOGIC_TOP_ICON_MAX_SCALE				2.0f
#define CYMO_WORLD_LOGIC_MAX_MESSAGE_COMPONENT_COUNT	5
#define CYMO_WORLD_LOGIC_MESSAGE_DURATION				3.0f


namespace CYMO
{

	//IconStrings
	class IconStrings
	{
	public:
		IconStrings(const QString &a_icon, const QString &a_anim, const QString &a_title) : icon(a_icon), anim(a_anim), title(a_title) {}
		QString icon;
		QString anim;
		QString title;
	};

}

using namespace CYMO;

//WorldLogic

template<>
WorldLogic *Singleton<WorldLogic>::_instance = NULL;

WorldLogic::WorldLogic() :
_world(0),
_focus_entity(NULL),
_initialised(false),
_key_repeat_delay(500),
_key_repeat_interval(50),
_key_repeat_event(NULL),
_key_repeat_time(0),
_arrow_node(NULL),
_arrow_icon(NULL),
_info_node(NULL),
_info_icon(NULL),
_current_camera_logic(-1),
_last_camera_logic(NULL),
_info_time(-1),
_quit_time(-1.0f),
_last_event_handler_in(NULL),
_ghost_mode(false),
_communication_open(false),
_messenger(NULL),
_historic(NULL),
_historic_time(-1.0f),
_historic_index(0),
_first_group(true),
_icon_visibility_time(0.0f),
_point_out_time(0.0f),
_last_look_position(Ogre::Vector3::ZERO),
_admin_mode(false),
_admin_word("admin"),
_admin_len(5),
_admin_index(0),
_current_checkpoint(NULL),
_current_flight(NULL)
{
	_cursor.mode = WCM_NONE;
	startTimer(__min(_key_repeat_interval, _key_repeat_delay) / 8);
}

WorldLogic::~WorldLogic(void)
{
	detach_logics();	
}

bool WorldLogic::initialise()
{
	_world = World::instance();
	_initialised = true;
	return _initialised;
}

void WorldLogic::attach_logics()
{
	if (_world->is_loaded()) {
		//camera logics
		_camera_logics.append(new CameraLogicWalk("Free Walk"));
		camera_fly = new CameraLogicFly("Free Fly");
		_camera_logics.append(camera_fly);
		_camera_logics.append(new CameraLogicFollow("Third Person"));
		_camera_logics.append(new CameraLogicHead("First Person"));
		if (_world->_get_mode() == "release")
			_current_camera_logic = 2;
		else
			_current_camera_logic = 0;
		_camera_logics[_current_camera_logic]->attach();
		//arrow icon
		_arrow_node = _world->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();
		_arrow_icon = IconManager::instance()->create_icon("world_arrow", "arrow", true);		
		_arrow_icon->attach_to(_arrow_node);
		_arrow_icon->set_height(CYMO_WORLD_LOGIC_ARROW_ICON_HEIGHT);
		//info icon
		_info_node = _world->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();
		_info_icon = IconManager::instance()->create_icon("info_arrow", "info", true);		
		_info_icon->attach_to(_info_node);
		_info_icon->set_height(CYMO_WORLD_LOGIC_INFO_ICON_HEIGHT);
		//top icons		
		QList<IconStrings> top_icon_names;
		top_icon_names.append(IconStrings("icon_cine_camera", "anim_cinema_camera", "Vision caméra [F1]"));
		top_icon_names.append(IconStrings("icon_head_camera", "anim_eye_camera", "Vision subjective [F1]"));
		top_icon_names.append(IconStrings("icon_ghost", "anim_ghost", "Mode fantôme [F2]"));
		top_icon_names.append(IconStrings("icon_solid", "anim_solid", "Mode normal [F2]"));
		//top_icon_names.append(QPair<QString, QString>("icon_join_group", "anim_join_group"));
		top_icon_names.append(IconStrings("icon_message", "anim_papers", "Messages [F3]"));
		top_icon_names.append(IconStrings("icon_target", "anim_arrow", "Hall d'entrée [F4]"));
		top_icon_names.append(IconStrings("icon_chat", "anim_letter", "Ecrire [ENTREE]"));
		top_icon_names.append(IconStrings("icon_talk", "anim_talk", "Parler [ESPACE]"));
		top_icon_names.append(IconStrings("icon_quit_group", "anim_join_group", "Quitter le groupe"));		
		for (int i = 0; i < top_icon_names.size(); i++) {
			Ogre::SceneNode *icon_node = NodeTemplateManager::instance()->apply_template(top_icon_names[i].icon, CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX);
			if (icon_node) {
				TopIcon *top_icon = static_cast<TopIcon *>(IconManager::instance()->create_icon(top_icon_names[i].icon + CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX, "top", false, icon_node));
				if (top_icon) {
					Ogre::SceneNode *attach_node = _world->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();
					top_icon->attach_to(attach_node, Ogre::Vector3::ZERO, true);
					top_icon->set_animation(top_icon_names[i].anim);
					top_icon->set_height(CYMO_WORLD_LOGIC_TOP_ICON_HEIGHT);
					top_icon->add_listener(this);
					top_icon->active_rotation(false);
					top_icon->set_max_scale(CYMO_WORLD_LOGIC_TOP_ICON_MAX_SCALE);									
					top_icon->set_title(top_icon_names[i].title, Ogre::Vector3::ZERO, CYMO_WORLD_LOGIC_TOP_ICON_HEIGHT, false);					
					_top_icons.append(top_icon);
				}
				else
					NodeTemplateManager::instance()->destroy_node(icon_node);
			}
		}	
		_update_icon_visibility();
		//messenger
		_messenger = new MessengerComponent;
		_messenger->hide();
		//historic
		_historic = new MessageHistoric;
		_historic_index = 0;
		for (int i = 0; i < CYMO_WORLD_LOGIC_MAX_MESSAGE_COMPONENT_COUNT; i++)
			_message_components.append(NULL);
	}
}

void WorldLogic::detach_logics()
{
	//camera logics
	if (_last_camera_logic) {
		_last_camera_logic->detach();
		_last_camera_logic = NULL;
	}
	for (int i = 0; i < _camera_logics.size(); i++)
		delete _camera_logics[i];
	_camera_logics.clear();
	_current_camera_logic = -1;
	if (_arrow_node) { //arrow icon
		_arrow_node->detachAllObjects();
		_world->_get_scene_manager()->destroySceneNode(_arrow_node);
		IconManager::instance()->destroy_icon("world_arrow");
		_arrow_node = NULL;
		_arrow_icon = NULL;
	}
	if (_info_node) { //arrow icon
		_info_node->detachAllObjects();
		_world->_get_scene_manager()->destroySceneNode(_info_node);
		IconManager::instance()->destroy_icon("info_arrow");
		_info_node = NULL;
		_info_icon = NULL;
	}
	for (int i = 0; i < _top_icons.size(); i++) { //top icons
		Ogre::SceneNode *attach_node = _top_icons[i]->get_attached_node();
		IconManager::instance()->destroy_icon(_top_icons[i]->icon_name());
		_world->_get_scene_manager()->destroySceneNode(attach_node);		
	}	
	_top_icons.clear();
	//messenger
	if (_messenger) {
		delete _messenger;
		_messenger = NULL;
	}
	//historic
	if (_historic) {
		delete _historic;
		_historic = NULL;
	}
	for (int i = 0; i < _message_components.size(); i++)
		if (_message_components[i])
			delete _message_components[i];
	_message_components.clear();
}

void WorldLogic::_set_focus(Ogre::Entity *entity)
{
	EventHandler *new_event_handler = _world->_get_event_handler(entity);
	if (!new_event_handler) 
		entity = NULL;
	if (_focus_entity == entity) 
		return;
	if (_focus_entity) { //unfocus		
		EventHandler *event_handler = _world->_get_event_handler(_focus_entity);
		if (event_handler->is_focusable()) {
			QFocusEvent focus_ev(QEvent::FocusOut);
			QApplication::sendEvent(event_handler->object(), &focus_ev);
#if 0
			Ogre::SceneNode *node = focused->getParentSceneNode();
			if (node) 
				node->showBoundingBox(false);
#endif
		}
		if (_key_repeat_event) {
			delete _key_repeat_event;
			_key_repeat_event = NULL;
		}		
	}
	_focus_entity = entity;
	if (_focus_entity) { //focus
		EventHandler *event_handler = new_event_handler;
		if (event_handler->is_focusable()) { 
			QFocusEvent focus_ev(QEvent::FocusIn);
			QApplication::sendEvent(event_handler->object(), &focus_ev);
			QApplication::sendEvent(event_handler->object(), &QEvent(QEvent::Enter));
#if 0
			Ogre::SceneNode *node = focused->getParentSceneNode();
			if (node) 
				node->showBoundingBox(true);
#endif
		}
		else
			_focus_entity = NULL;
	} 
}

void WorldLogic::_update_focus()
{
	if (_focus_entity && !_focus_entity->isVisible())
		_set_focus(NULL);
}

void WorldLogic::key_event(QKeyEvent* event)
{
	if (!_initialised || !_world->is_loaded()) 
		return;		
	_update_focus();
	if (_cursor.mode == WCM_INFO) //quit info mode
		_cursor.mode = WCM_NONE;
	const bool escape_pressed = event->type() == QEvent::KeyPress && event->key() == Qt::Key_Escape;
	_quit_time = escape_pressed ? 0.0f : -1.0f;
	if (_focus_entity && escape_pressed) {
		_set_focus(NULL);
		event->setAccepted(true);
		return;
	}
	Actor *main_actor = _world->actor_service()->get_main_actor();			
	if (_focus_entity) {
		if (_key_repeat_event) {
			delete _key_repeat_event;
			_key_repeat_event = NULL;
		}
		if (event->type() == QEvent::KeyPress) {
			_key_repeat_event = new QKeyEvent(QEvent::KeyPress, event->key(), event->modifiers(), event->text(), true);
			_key_repeat_time = sys->elapsed_time() + _key_repeat_delay;
		}
		QApplication::sendEvent(_world->_get_event_handler(_focus_entity)->object(), event);
	}
	else if (escape_pressed) {
		_cursor.mode = WCM_NONE;
		if (main_actor)
			main_actor->stop();
		if (_historic) {
			_historic_index = _historic->get_message_count();
			_historic_time = -1.0f;
		}
	}
	else if (event->type() == QEvent::KeyPress)  {		
		if (event->text() == QString(_admin_word[_admin_index])) {
			_admin_index++;
			if (_admin_index == _admin_len) {
				_admin_index = 0;
				_admin_mode = !_admin_mode;
				if (_admin_mode)
					_world->show_message("Admin mode actived", WMT_DEBUG);
				else
					_world->show_message("Admin mode desactived", WMT_DEBUG);
			}
		}
		else
			_admin_index = 0;
		switch (event->key()) 
		{
		case Qt::Key_Enter:
		case Qt::Key_Return:
			if (_communication_open && _messenger) {
				_messenger->show();
				_set_focus(_messenger->get_entity());
				_update_icon_visibility();
			}
			break;		
		case Qt::Key_Space:
			if (_communication_open) {
				_world->voice()->start_talk_to(_communication_group);				
				_update_icon_visibility();
			}
			break;
		case Qt::Key_F1:
			if (_camera_logics.size()) {
				if (_admin_mode) {
					if (camera_fly)
						camera_fly->set_flight(NULL);
					_current_camera_logic = (_current_camera_logic + 1) % _camera_logics.size();
					_world->show_message("Camera: " + _camera_logics[_current_camera_logic]->name(), WMT_DEBUG);
				}
				else {
					if (_current_camera_logic == 2)
						_current_camera_logic = 3;
					else
						_current_camera_logic = 2;
				}
				_update_icon_visibility();
			}
			break;
		case Qt::Key_F2:
			_ghost_mode = !_ghost_mode;
			_world->actor_service()->set_ghost_mode(_ghost_mode);
			_update_icon_visibility();
			break;
		case Qt::Key_F3: 
			_historic_index--;
			if (_historic_index < 0)
				_historic_index = 0;
			if (_historic_time < 0.0f)
				_historic_time = 0.0f;
			break;
		case Qt::Key_F5: 
			if (_admin_mode && _camera_logics.size())
				_camera_logics[_current_camera_logic]->change_camera_mode();
			break;
		case Qt::Key_F6: 
			if (_admin_mode)
			{
				ScreenServiceInterface *screen_service = _world->screen_service();
				if (screen_service) {
					int max_weight = screen_service->get_max_weight();
					max_weight -= 50;
					if (max_weight < 100)
						max_weight = 100;
					screen_service->set_max_weight(max_weight);
					_world->show_message("Max bandwidth: " + qNum(max_weight) + " kb/s", WMT_DEBUG);
				}
			}
			break;
		case Qt::Key_F7:
			if (_admin_mode)
			{
				ScreenServiceInterface *screen_service = _world->screen_service();
				if (screen_service) {
					int max_weight = screen_service->get_max_weight();
					max_weight += 50;
					if (max_weight > 1000)
						max_weight = 1000;
					screen_service->set_max_weight(max_weight);
					_world->show_message("Max bandwidth: " + qNum(max_weight) + " kb/s", WMT_DEBUG);
				}
			}
			break;
		case Qt::Key_F8:
			if (_admin_mode)
			{
				ScreenServiceInterface *screen_service = _world->screen_service();
				if (screen_service) {
					const bool show_grid = screen_service->get_show_grid();
					screen_service->set_show_grid(show_grid);
					_world->show_message("Show screen grids: " + qNum(show_grid), WMT_DEBUG);
				}
			}
			break;
		case Qt::Key_F9:			
			_world->_flip_show_info();
			break;
		case Qt::Key_F10:	
			if (_admin_mode) {				
				_current_flight = FlightManager::instance()->create_flight(QDateTime::currentDateTime().toString());
				if (_current_flight)
					_world->show_message("New flight created: " + _current_flight->name(), WMT_DEBUG);
			}
			else {				
				if (!_current_flight) //init or loop
					_flight_iterator = FlightManager::instance()->get_flight_iterator();
				_current_flight = FlightManager::instance()->get_next_flight(_flight_iterator);	
				if (camera_fly)
					camera_fly->set_flight(_current_flight);				
				if (_current_flight)
					_world->show_message(_current_flight->name(), WMT_PLAYER);
				else
					_world->show_message("Aucune vue sélectionnée", WMT_PLAYER);
			}
			break;
		case Qt::Key_F11:	
			if (_admin_mode) {
				Ogre::Camera *camera = _world->_get_camera();
				if (_current_flight && camera) {
					_current_flight->add_point(camera->getDerivedPosition(), camera->getDerivedOrientation());
					_world->show_message("Flight position #" + qNum(_current_flight->get_point_count()) + " added", WMT_DEBUG);
				}			
			}
			else if (_current_flight) {
				if (camera_fly)
					camera_fly->set_flight(_current_flight);
				_current_camera_logic = 1;
				_world->show_message("Présentation activée", WMT_PLAYER);
			}
			break;
		case Qt::Key_F12:	
			if (_admin_mode) {
				FlightManager::instance()->save_to_file(QCoreApplication::applicationDirPath() + "/" + "cymo.flight.xml");
				_world->show_message("Flights save to file cymo.flight.xml", WMT_DEBUG);
			}
			break;
		}
	}
	else if (event->type() == QEvent::KeyRelease)  {
		switch (event->key()) 
		{
		case Qt::Key_Space:
			if (_communication_open) {
				_world->voice()->stop_talk_to();	
				_update_icon_visibility();
			}
			break;
		}
	}
	if (_current_camera_logic >= 0 && !event->isAccepted()) 
		QApplication::sendEvent(_camera_logics[_current_camera_logic], event);
}

void WorldLogic::mouse_event(QMouseEvent* event)
{
	if (!_initialised || !_world->is_loaded()) 
		return;	
	_update_focus();	
	QPoint mouse_pos = event->pos();	
	VisibilityHitPoint hit_point = _world->visibility_service()->get_hit_point(event->pos());
	EventHandler *event_handler = _world->_get_event_handler(hit_point.entity);
	if (!event->buttons()) {
		if (_last_event_handler_in && event_handler != _last_event_handler_in)  { //enter
			QEvent leave_event(QEvent::Leave);
			QApplication::sendEvent(_last_event_handler_in->object(), &leave_event);
			_last_event_handler_in = NULL;
		}
		if (event_handler && event_handler != _last_event_handler_in) { //leave			
			QEvent enter_event(QEvent::Enter);
			QApplication::sendEvent(event_handler->object(), &enter_event);
			_last_event_handler_in = event_handler;
		}
	}
	switch (event->type()) 
	{
	case QEvent::MouseButtonPress: //give focus on press button
		{
			Actor *main_actor = _world->actor_service()->get_main_actor();
			if (main_actor)
				main_actor->stop();
			_target.info_hit_point.clear();
			//update focus
			if (event->button() == Qt::RightButton) 
				_cursor.mode = WCM_LOOK;
			else {
				if (_cursor.mode == WCM_LOOK) //quit look mode (security check)
					_cursor.mode = WCM_NONE;
				//give focus to selected entity
				_set_focus(hit_point.entity);				
				if (event_handler) //transmit event to specific handler
					QApplication::sendEvent(event_handler->object(), event);
				if (!event->isAccepted()) { //active info mode
					_cursor.mode = WCM_INFO;
					_info_time = -sys->elapsed_time();
				}
			}
		}
		break;
	case QEvent::MouseButtonDblClick: //double click
		if (_cursor.mode == WCM_LOOK) //quit look mode
			_cursor.mode = WCM_NONE;
		if (event->button() == Qt::LeftButton) {			
			if (event_handler) { //transmit event to specific handler					
				_cursor.mode = WCM_NONE; //quit current mode
				QApplication::sendEvent(event_handler->object(), event);								
			}
			else { //transmit event to generic handler
				if (_cursor.mode == WCM_INFO && !hit_point.is_empty()) {
					Actor *main_actor = _world->actor_service()->get_main_actor();
					if (main_actor && hit_point.is_ground()) {
						main_actor->walk_to(hit_point.position);
						_target = _cursor;
					}
				}
			}			
		}
		break;
	case QEvent::MouseButtonRelease: //release
		{
			if (_cursor.mode == WCM_INFO && _info_time < 0) //quit info mode (time out)
				_info_time = -_info_time;		
			if (_cursor.mode == WCM_LOOK) //quit look mode
				_cursor.mode = WCM_NONE;
			if (_focus_entity && event->button() == Qt::LeftButton) //transmit event to focused handler
				QApplication::sendEvent(_world->_get_event_handler(_focus_entity)->object(), event);		
		}
		break;
	case QEvent::MouseMove:
		{
			//if (_cursor.mode == WCM_INFO && event->buttons() && !(event->buttons() & Qt::LeftButton)) //quit info mode if another button than left is pressed
			//_cursor.mode =  WCM_NONE;
			if (_cursor.mode == WCM_LOOK && !(event->buttons() & Qt::RightButton)) //quit look mode			
				_cursor.mode =  WCM_NONE;	
			if (_focus_entity && !(event->buttons() & Qt::RightButton)) //transmit event to focused handler
				QApplication::sendEvent(_world->_get_event_handler(_focus_entity)->object(), event);		
		}
		break;		
	}
	//2D cursor -> 3D cursor
	if (_cursor.mode == WCM_INFO) {
		if (event->buttons() & Qt::LeftButton) {
			_cursor.info_mouse_pos = mouse_pos;
			_cursor.info_hit_point = hit_point;
		}
	}
	else {
		_cursor.info_mouse_pos = QPoint();
		_cursor.info_hit_point.clear();
	}
	//camera handlers
	if (_current_camera_logic >= 0 && !event->isAccepted()) 
		QApplication::sendEvent(_camera_logics[_current_camera_logic], event);
}

void WorldLogic::wheel_event(QWheelEvent* event)
{
	if (!_initialised || !_world->is_loaded()) 
		return;
	_update_focus();
	if (_focus_entity) //transmit event to focused handler
		QApplication::sendEvent(_world->_get_event_handler(_focus_entity)->object(), event);
	else //quit all modes
		_cursor.mode = WCM_NONE;
	if (_current_camera_logic >= 0 && !event->isAccepted()) 
		QApplication::sendEvent(_camera_logics[_current_camera_logic], event);
}

void WorldLogic::close_event(QCloseEvent *close_event)
{
	QApplication::quit();
}

void WorldLogic::focus_event(QFocusEvent *focus_event)
{
	if (!_initialised) 
		return;
	_cursor.mode = WCM_NONE;
	if (_current_camera_logic >= 0 && !focus_event->isAccepted()) 
		QApplication::sendEvent(_camera_logics[_current_camera_logic], focus_event);	
}

void WorldLogic::move_event(QMoveEvent *move_event)
{
	_window_pos = move_event->pos();
	if (!_initialised) 
		return;	
	_world->_on_window_change(_window_pos, _window_size);
	_cursor.mode = WCM_NONE;
}

void WorldLogic::resize_event(QResizeEvent *resize_event)
{
	_window_size = resize_event->size();
	if (!_initialised) 
		return;	
	_world->_on_window_change(_window_pos, _window_size);
	_cursor.mode = WCM_NONE;
}

void WorldLogic::update(Ogre::Camera &camera, float elapsed_time)
{
	if (!_initialised || _current_camera_logic < 0) 
		return;
	_update_focus();
	if (_quit_time >= 0.0f) {
		_quit_time += elapsed_time;
		if (_quit_time >= CYMO_WORLD_LOGIC_QUIT_DURATION)
			QApplication::quit();
	}
	if (_cursor.mode == WCM_INFO && _info_time >= 0) {
		if ((sys->elapsed_time() - _info_time) >= CYMO_WORLD_LOGIC_CURSOR_MODE_INFO_DURATION * 1000)
			_cursor.mode = WCM_NONE;	
	}		
	//update camera logic
	CameraLogic *camera_logic = _camera_logics[_current_camera_logic];
	if (camera_logic != _last_camera_logic) {
		if (_last_camera_logic)
			_last_camera_logic->detach();
		camera_logic->attach();
		_last_camera_logic = camera_logic;
	}
	camera_logic->update(camera, _cursor, elapsed_time);
	bool show_arrow = false, show_info = false;
	if (_cursor.mode == WCM_INFO) { 
		_cursor.info_hit_point = _world->visibility_service()->get_hit_point(_cursor.info_mouse_pos, true);
		if (_target.info_hit_point.is_ground()) { //target cursor			
			Zone *zone = NULL;
			if (_target.info_hit_point.is_entity()) //use more precise zone entity
				zone = ZoneManager::instance()->get_zone_by_entity(_target.info_hit_point.entity);
			if (!zone)
				zone = _world->ground_service()->get_zone(_target.info_hit_point.position);
			if (zone) { 
				_arrow_node->setPosition(_target.info_hit_point.position);		
				_arrow_node->resetOrientation();
				_arrow_icon->set_title(zone->description());
				_arrow_icon->set_state(1);		
				show_arrow = true;
			}			
		}
		else if (_cursor.info_hit_point.is_ground()) { //ground cursor					
			Zone *zone = NULL;
			Ogre::Vector3 cursor_position = _world->ground_service()->clamp_to_ground(_cursor.info_hit_point.position);
			if (_cursor.info_hit_point.is_entity()) //use more precise zone entity
				zone = ZoneManager::instance()->get_zone_by_entity(_cursor.info_hit_point.entity);
			if (!zone)
				zone = _world->ground_service()->get_zone(cursor_position);			
			if (zone) {
				_arrow_node->setPosition(cursor_position);			
				_arrow_node->resetOrientation();
				_arrow_icon->set_title(zone->description());
				_arrow_icon->set_state(0);		
				show_arrow = true;
			}
		}
		else if (_cursor.info_hit_point.is_defined()) { //entity cursor					
			Zone *zone = ZoneManager::instance()->get_zone_by_entity(_cursor.info_hit_point.entity);
			if (zone && zone->description().indexOf('#') != 0) {
				_info_node->setPosition(_cursor.info_hit_point.position);			
				_info_node->lookAt(_cursor.info_hit_point.position + _cursor.info_hit_point.normal, Ogre::Node::TS_WORLD, Ogre::Vector3::UNIT_Y);
				_info_icon->set_title(zone->description());
				_info_icon->set_state(0);		
				show_info = true;
			}
		}
	}
	else
		_target.info_hit_point.clear();
	//arrow
	if (show_arrow)
		_arrow_icon->show();		
	else
		_arrow_icon->hide();			
	_arrow_icon->update(elapsed_time);
	//info
	if (show_info)
		_info_icon->show();		
	else
		_info_icon->hide();			
	_info_icon->update(elapsed_time);
	//tops
	for (int i = 0; i < _top_icons.size(); i++)
		_top_icons[i]->update(elapsed_time);
	//historic
	if (_historic_time >= 0) {
		_historic_time += elapsed_time;
		if (_historic_time >= CYMO_WORLD_LOGIC_MESSAGE_DURATION) {
			if (_historic_index+1 < _historic->get_message_count()) {
				_historic_index++;
				_historic_time = 0.0f;
			}
			else {
				_historic_index = _historic->get_message_count();
				_historic_time = -1.0f;
			}
			_update_icon_visibility();
		}
	}
	//layout
	_do_layout(camera);
	//visibility
	_icon_visibility_time += elapsed_time;
	if (_icon_visibility_time > 0.5f)
		_update_icon_visibility();
#if 1
	//main actor logic
	Actor *main_actor = _world->actor_service()->get_main_actor();			
	if (main_actor && main_actor->is_idle()) {
		if (_cursor.mode == WCM_INFO &&  !_cursor.info_hit_point.is_empty()) {
			if ((_cursor.info_hit_point.position - _last_look_position).length() < 0.1f) //same position
				_point_out_time += elapsed_time;
			else
				_point_out_time = 0.0f;
			_last_look_position = _cursor.info_hit_point.position;
			if (_point_out_time > CYMO_WORLD_LOGIC_LOOK_TO_POINT_OUT_DURATION)
				main_actor->point_out(_cursor.info_hit_point.position);
			else
				main_actor->look_to(_cursor.info_hit_point.position);		
		}
		else {
			_point_out_time = 0.0f;
			main_actor->relax();
		}
	}
	else
		_point_out_time = 0.0f;
#endif
}

void WorldLogic::timerEvent(QTimerEvent *event)
{
	if (_key_repeat_event && sys->elapsed_time() > _key_repeat_time) {
		_update_focus();
		if (_focus_entity)
			QApplication::sendEvent(_world->_get_event_handler(_focus_entity)->object(), _key_repeat_event);
		_key_repeat_time += _key_repeat_interval;
	}
}

void WorldLogic::_do_layout(Ogre::Camera &camera)
{
	const Ogre::Vector3 *corners = camera.getWorldSpaceCorners();
	Ogre::Vector3 zdir = camera.getDirection();
	Ogre::Vector3 hdir = corners[3] - corners[2];
	Ogre::Vector3 vdir = corners[1] - corners[2];	
	Ogre::Vector3 org = corners[2];
	const float width = hdir.normalise();
	const float height = vdir.normalise();
	const float icon_margin = CYMO_WORLD_LOGIC_TOP_ICON_MARGIN;
	const float icon_hspace = icon_margin * 0.5f;
	const float detph = CYMO_WORLD_LOGIC_TOP_ICON_HEIGHT * CYMO_WORLD_LOGIC_TOP_ICON_MAX_SCALE;
	float total_width = 0; 	
	for (int i = 0; i < _top_icons.size(); i++) {
		if (_top_icons[i]->is_visible()) {
			Ogre::Vector3 icon_size = _top_icons[i]->get_size(false);
			total_width += icon_size.x + icon_hspace;
		}
	}
	total_width -= icon_hspace; //remove last
	//qDebug() << "[WorldLogic::_do_layout] w " + qNum(width) + ", h " + qNum(height) + ", tw " + qNum(total_width) + ", z " + qNum(min_z);
	Ogre::Quaternion camera_orientation = camera.getOrientation();
	Ogre::Quaternion camera_orientation_inv;
	camera_orientation_inv.FromAxes(-camera_orientation.xAxis(), camera_orientation.yAxis(), -camera_orientation.zAxis());
	Ogre::Vector3 pos = org + hdir * (width - total_width) * 0.5f + vdir * (height - 0.2f * icon_margin) + zdir * detph * 0.5;
	for (int i = 0; i < _top_icons.size(); i++) {
		if (_top_icons[i]->is_visible()) {
			Ogre::Vector3 icon_size = _top_icons[i]->get_size(false);
			Ogre::SceneNode *attached_node = _top_icons[i]->get_attached_node();
			attached_node->setOrientation(camera_orientation);
			attached_node->pitch(Ogre::Radian(.5 * _top_icons[i]->get_scale() / CYMO_WORLD_LOGIC_TOP_ICON_MAX_SCALE));
			const float y_offset = (icon_size.y * _top_icons[i]->get_scale() - icon_size.y) * 0.5;
			attached_node->setPosition(pos + hdir * (icon_size.x * 0.5f) - vdir * y_offset);			
			pos += hdir * (icon_size.x + icon_hspace);
		}
	}
	if (_messenger && _messenger->is_visible()) { //messenger
		Ogre::Vector3 position(org + hdir * width * 0.5f + vdir * height * 0.75f + zdir * detph);
		_messenger->get_node()->setPosition(position);
		_messenger->get_node()->setOrientation(camera_orientation_inv);
	}
	//historic	
	const int max_historic_index = __min(_historic->get_message_count(), _historic_index + CYMO_WORLD_LOGIC_MAX_MESSAGE_COMPONENT_COUNT);
	const float y_offset = icon_margin * 0.5;
	const float z_offset = icon_margin;
	const int message_count = max_historic_index - _historic_index;
	pos = org + hdir * width * 0.5f + vdir * y_offset + zdir * detph * 0.5;	
	//pos = org + hdir * width * 0.5f + vdir * height + zdir * (detph * 0.5 + z_offset * message_count);	
	float alpha_t = (_historic_time < 0 ? 0 : _historic_time) / CYMO_WORLD_LOGIC_MESSAGE_DURATION;
	int index;
	for (index = _historic_index; index < max_historic_index; index++) {
		int message_id = index % CYMO_WORLD_LOGIC_MAX_MESSAGE_COMPONENT_COUNT;
		if (!_message_components[message_id])
			_message_components[message_id] = new MessageComponent(message_id, this);		
		MessageComponent *message_component = _message_components[message_id];
		const MessageItem *item = _historic->get_message(index);
		message_component->show(item->message, index);
		const int i = index -_historic_index;
		message_component->get_node()->setPosition(pos + (vdir * y_offset + zdir * z_offset) * (i - alpha_t));
		message_component->get_node()->setOrientation(camera_orientation_inv);		
	}
	for (; index < _historic_index + CYMO_WORLD_LOGIC_MAX_MESSAGE_COMPONENT_COUNT; index++) {
		int message_id = index % CYMO_WORLD_LOGIC_MAX_MESSAGE_COMPONENT_COUNT;
		if (_message_components[message_id])
			_message_components[message_id]->hide();
	}
}

void WorldLogic::_update_icon_visibility()
{
	//camera
	if (_camera_logics[_current_camera_logic]->name() == "Third Person") {
		IconManager::instance()->get_icon("icon_cine_camera"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->hide();
		IconManager::instance()->get_icon("icon_head_camera"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();
	}
	else if (_camera_logics[_current_camera_logic]->name() == "First Person") {
		IconManager::instance()->get_icon("icon_cine_camera"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();
		IconManager::instance()->get_icon("icon_head_camera"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->hide();
	}
	else {
		IconManager::instance()->get_icon("icon_cine_camera"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();
		IconManager::instance()->get_icon("icon_head_camera"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();
	}
	//ghost
	if (_ghost_mode) {
		IconManager::instance()->get_icon("icon_solid"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();
		IconManager::instance()->get_icon("icon_ghost"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->hide();
	}
	else {
		IconManager::instance()->get_icon("icon_solid"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->hide();
		IconManager::instance()->get_icon("icon_ghost"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();
	}
	//communication
	if (_communication_open) {		
		IconManager::instance()->get_icon("icon_chat"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();
		IconManager::instance()->get_icon("icon_talk"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();		
		IconManager::instance()->get_icon("icon_quit_group"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();
	}
	else {		
		IconManager::instance()->get_icon("icon_chat"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->hide();
		IconManager::instance()->get_icon("icon_talk"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->hide();		
		IconManager::instance()->get_icon("icon_quit_group"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->hide();
	}
	//message
	if (_historic && _historic->get_message_count())
		IconManager::instance()->get_icon("icon_message"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->show();
	else
		IconManager::instance()->get_icon("icon_message"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)->hide();	
	if (_communication_open) {
		//message icon
		bool checked = _messenger && _messenger->is_visible();
		Icon *chat_icon = IconManager::instance()->get_icon("icon_chat"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX);
		if (checked != chat_icon->is_checked()) {
			chat_icon->set_checked(checked);
			chat_icon->set_state(checked ? 4 : 0);
		}
		//talk icon	
		checked = _world->voice()->is_talking();
		Icon *talk_icon = IconManager::instance()->get_icon("icon_talk"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX);
		if (checked != talk_icon->is_checked()) {
			talk_icon->set_checked(checked);
			talk_icon->set_state(checked ? 4 : 0);
		}
	}
	//target
	bool hide_target_icon = true;
	Actor *main_actor = _world->actor_service()->get_main_actor();			
	if (main_actor) {
		Checkpoint *checkpoint = _world->ground_service()->get_checkpoint_by_point("main", main_actor->get_position());
		if (checkpoint && checkpoint->position().distance(main_actor->get_position()) > checkpoint->radius()) {			
			Zone *zone = ZoneManager::instance()->get_zone_by_name(checkpoint->zone());
			if (zone) {
				_current_checkpoint = checkpoint;
				Icon *target_icon = IconManager::instance()->get_icon("icon_target"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX);
				target_icon->set_title(zone->description(), Ogre::Vector3::ZERO, CYMO_WORLD_LOGIC_TOP_ICON_HEIGHT, false);
				target_icon->show();
				hide_target_icon = false;
			}
		}
	}
	if (hide_target_icon) {
		_current_checkpoint = NULL;
		Icon *target_icon = IconManager::instance()->get_icon("icon_target"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX);		
		target_icon->hide();
		target_icon->set_state(0);
	}
}

void WorldLogic::on_click(Icon *icon)
{
	QString change_camera;
	bool need_update = true;
	if (icon->icon_name() == "icon_cine_camera"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)
		change_camera = "Third Person";
	else if (icon->icon_name() == "icon_head_camera"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)
		change_camera = "First Person";
	else if (icon->icon_name() == "icon_ghost"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX) {
		_ghost_mode = true;
		_world->show_message("Ghost mode", WMT_DEBUG);		
		_world->actor_service()->set_ghost_mode(_ghost_mode);
	}
	else if (icon->icon_name() == "icon_solid"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX) {
		_ghost_mode = false;
		_world->show_message("Solid mode", WMT_DEBUG);		
		_world->actor_service()->set_ghost_mode(_ghost_mode);
	}
	else if (icon->icon_name() == "icon_message"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX) {
		_historic_index -= CYMO_WORLD_LOGIC_MAX_MESSAGE_COMPONENT_COUNT;
		if (_historic_index < 0)
			_historic_index = 0;
		if (_historic_time < 0.0f)
			_historic_time = 0.0f;
	}
	else if (icon->icon_name() == "icon_target"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX) {
		Actor *main_actor = _world->actor_service()->get_main_actor();			
		if (main_actor && _current_checkpoint) {
			const Ogre::Vector3 new_position = _current_checkpoint->get_random_point(Ogre::Vector3(1, 0, 1));
			main_actor->teleport(new_position);
			_current_checkpoint = NULL;
		}
	}
	else if (icon->icon_name() == "icon_chat"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX) {
		if (_communication_open)
			_messenger->show();
	}
	else if (icon->icon_name() == "icon_talk"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX) {
		if (_communication_open) {
			if (_world->voice()->is_talking())
				_world->voice()->stop_talk_to();
			else
				_world->voice()->start_talk_to(_communication_group, true);
		}
	}
	else if (icon->icon_name() == "icon_quit_group"CYMO_WORLD_LOGIC_TOP_ICON_SUFFIX)
		_world->group_service()->quit_group(_communication_group);
	else
		need_update = false;
	if (!change_camera.isEmpty()) {
		for (int i = 0; i < _camera_logics.size(); i++) {
			if (_camera_logics[i]->name() == change_camera) {
				_current_camera_logic = i;
				break;
			}
		}
	}
	if (need_update)
		_update_icon_visibility();
}

void WorldLogic::game_event(Event *event)
{
	if (event->type() == EventManager::instance()->get_type("main_group_open")) {
		QStringList messages;
		NetGroupID group_id = event->params().value("group_id", "-1").toInt();
		QString player = event->params().value("player");		
		if (player.isEmpty()) {			
			NetGroup *group = _world->group_service()->get_group(group_id);	
			if (group && group->size() == 2)
				messages.append("Vous avez créé un groupe de discussion.");
			else
				messages.append("Vous avez rejoint un groupe de discussion.");
		}
		else
			messages.append(player + " a ouvert un groupe de discussion avec vous.");
		if (_first_group) {
			messages.append("Appuyez sur [ENTREE] pour écrire un message.");
			messages.append("Maintenez la touche [ESPACE] pour parler.");
			_first_group = false;
		}
		_world->show_messages(messages, WMT_PLAYER);		
		_communication_open = true;
		_communication_group = group_id;
		_update_icon_visibility();
	}
	else if (event->type() == EventManager::instance()->get_type("main_group_add"))
		_world->show_message(event->params().value("player") + " vient de rejoindre votre groupe de discussion.", WMT_PLAYER);
	else if (event->type() == EventManager::instance()->get_type("main_group_del"))
		_world->show_message(event->params().value("player") + " s'est retiré de votre groupe de discussion.", WMT_PLAYER);
	else if (event->type() == EventManager::instance()->get_type("main_group_close")) {
		QString player = event->params().value("player");		
		if (player.isEmpty())
			_world->show_message("Vous avez quitté le groupe de discussion.", WMT_PLAYER);
		else
			_world->show_message(player + " a fermé votre groupe de discussion.", WMT_PLAYER);
		if (_world->voice()->is_talking())
			_world->voice()->stop_talk_to();
		_communication_open = false;
		_update_icon_visibility();
	}
	else if (event->type() == EventManager::instance()->get_type("message")) {
		_historic->add_message(event->params().value("text"), (WorldMessageType)event->params().value("type").toInt());
		if (_historic->get_message_count() - _historic_index > CYMO_WORLD_LOGIC_MAX_MESSAGE_COMPONENT_COUNT)
			_historic_index = _historic->get_message_count() - CYMO_WORLD_LOGIC_MAX_MESSAGE_COMPONENT_COUNT;
		if (_historic_time < 0)
			_historic_time = 0.0f;
		_update_icon_visibility();
	}
	else if (event->type() == EventManager::instance()->get_type("change_camera_logic")) {
		QString logic = event->params().value("logic");
		if (logic == "camera") {
			_current_camera_logic = 2;		
			_update_icon_visibility();
		}
		else if (logic == "subjective") {
			_current_camera_logic = 3;		
			_update_icon_visibility();
		}
	}
}

void WorldLogic::set_historic_index(int index)
{		
	if (index == _historic_index && index == _historic->get_message_count()-1)
		index = _historic->get_message_count();
	if (index < 0)
		index = 0;
	if (index > _historic->get_message_count())
		index = _historic->get_message_count();	
	_historic_index = index;
	if (index != _historic_index)
		_historic_time = 0.0f;
}