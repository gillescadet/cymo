//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubEntity.h"
//OGRE_END

#include "cymo_icon.h"
#include "cymo_node_template_manager.h"
#include "cymo_title_screen.h"
#include "cymo_screen_service_interface.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_world.h"

#include <QEvent>
#include <QtDebug>

using namespace CYMO;

#define CYMO_ICON_SCALE_DURATION	0.1f
#define CYMO_ICON_MAX_SCALE			5.0f

//Icon

Icon::Icon(const QString &name, bool indicator) :
_name(name),
_parent_node(NULL),
_node(NULL),
_title_node(NULL),
_node_offset(Ogre::Vector3::ZERO),
_rotation_speed(90),
_translation_speed(1),
_height(1),
_indicator(indicator),
_state(-1),
_scale(Ogre::Vector3::UNIT_SCALE),
_scaling_factor(1.0f),
_main_entity(NULL),
_active_rotation(true),
_title_screen(NULL),
_checked(false),
_scale_duration(CYMO_ICON_SCALE_DURATION),
_target_scale(1.0f),
_target_scale_time(-1),
_auto_update(true)
{
	set_max_scale(CYMO_ICON_MAX_SCALE);
}

Icon::~Icon()
{
	if (_node) {
		NodeTemplateManager::instance()->destroy_node(_node);
		NodeTemplateManager::instance()->destroy_node(_title_node);
	}
	if (_title_screen)
		World::instance()->screen_service()->destroy_screen(_title_screen->name());
}

void Icon::attach_to(Ogre::SceneNode *parent_node, Ogre::Vector3 node_offset, bool overlay)
{
	Q_ASSERT_X(!_parent_node, "Icon::attach", "icon node is already attached to a parent node");
	_parent_node = parent_node;
	_node_offset = node_offset;
	_overlay = overlay;
}

void Icon::add_listener(IconListener *icon_listener)
{
	_listeners.insert(icon_listener);
}

void Icon::remove_listener(IconListener *icon_listener)
{
	_listeners.remove(icon_listener);
}

bool Icon::is_visible() const
{
	return _parent_node && _node && _node->getParentSceneNode() == _parent_node;
}

void Icon::update(float delta_time)
{
	if (!is_visible())
		return;
	//title
	if (_title_node && _title_screen->is_visible()) {
		Ogre::Vector3 box_size =  get_size(true);
		float title_scale = _title_scale * _scaling_factor;
		const float title_distance = (World::instance()->_get_camera()->getDerivedPosition() - _parent_node->_getDerivedPosition()).length();
		title_scale *= 1.0f + title_distance * 0.1f;		
		_title_node->setScale(title_scale, title_scale, title_scale);		
		const Ogre::Quaternion parent_node_orientation = _parent_node->_getDerivedOrientation();
		Ogre::Vector3 parent_node_direction = parent_node_orientation.yAxis();
		//parent_node_direction *= parent_node_direction; //square in order to get x + y + z = 1
		const Ogre::Vector3 title_size = _title_screen->entity()->getWorldBoundingBox(true).getSize();
		//qDebug() << "[Icon::update] node dir " + qNum(parent_node_direction.x) + ", " + qNum(parent_node_direction.y) + ", " + qNum(parent_node_direction.z);
		//qDebug() << "[Icon::update] title size " + qNum(title_size.x) + ", " + qNum(title_size.y) + ", " + qNum(title_size.z);
		Ogre::Vector3 title_offset =  0.5 * parent_node_direction * title_size;
		title_offset = parent_node_orientation.Inverse() * title_offset;
		if (_title_top)
			_title_node->setPosition(_title_offset + Ogre::Vector3(0, box_size.y, 0) + title_offset);
		else
			_title_node->setPosition(_title_offset + - Ogre::Vector3(0, 0.5 * box_size.y, 0) - title_offset);
	}
	//rotation
	if (_active_rotation)
		_node->rotate(Ogre::Vector3::UNIT_Y, Ogre::Radian(Ogre::Degree(_rotation_speed)) * delta_time);
	//scale
	if (_auto_update)  {
		if (_target_scale_time >= 0.0f) {
			_target_scale_time += delta_time;
			if (_target_scale_time >= _scale_duration) {
				_target_scale_time = -1;
				_target_scale = 1;
				set_state(_normal_scale_state);
			}
		}
		float current_scale = get_scale();
		if (current_scale > _target_scale) { 
			current_scale -= delta_time * _scale_speed;
			current_scale = __max(_target_scale, current_scale);
			scale(current_scale);
		}
		else if (current_scale < _target_scale) { 
			current_scale += delta_time * _scale_speed;
			current_scale = __min(_target_scale, current_scale);
			scale(current_scale);
		}

	}
}

bool Icon::event(QEvent* event)
{
	switch (event->type()) {
		case QEvent::Leave:
			{
				for (QSet<IconListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
					(*it)->on_mouse_exit(this);
				if (_auto_update)
					_target_scale_time = 0.0f;			
				break;
			}
		case QEvent::Enter:
			{
				for (QSet<IconListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
					(*it)->on_mouse_over(this);
				if (_auto_update) {
					_target_scale_time = -1;
					_target_scale = _max_scale;
					set_state(_max_scale_state);
				}
				break;
			}
		case QEvent::MouseButtonDblClick:
			{
				for (QSet<IconListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
					(*it)->on_click(this);
				break;
			}
	}
	event->accept();
	return QObject::event(event);
}

void Icon::hide()
{
	if (is_visible()) {
		_parent_node->removeChild(_node);
		if (_title_node)
			_parent_node->removeChild(_title_node);
	}
}

void Icon::show()
{
	if (_check_entities() && !is_visible()) {
		_parent_node->addChild(_node);
		if (_title_node)
			_parent_node->addChild(_title_node);
	}
}

void Icon::set_state(int state)
{
	if (_state == state)
		return;
	if (_check_entities()) {
		_on_set_state(state);
		_state = state;
	}
}

bool Icon::_check_entities()
{
	if (!_parent_node)
		return false;
	if (_node)
		return true;
	_node = _get_icon_node();
	if (!_node)
		return false;
	Q_ASSERT_X(_node, "Icon::_check_entities", "node must be defined in derived class");
	NodeTemplateManager::instance()->fill_node_entities(_node, _entities);
	Q_ASSERT_X(_entities.size(), "Icon::_check_entities", "entities must be defined in derived class");		
	Ogre::Entity *biggest_entity = NULL;
	float biggest_volume = -1;
	for (int i = 0; i < _entities.size(); i++) {
		Ogre::Entity *entity = _entities[i];
		entity->setRenderQueueGroup(_overlay ? Ogre::RENDER_QUEUE_OVERLAY : Ogre::RENDER_QUEUE_MAIN);
		Ogre::Vector3 size = entity->getWorldBoundingBox(true).getSize();
		const float volume = size.x * size.y * size.z;
		if (volume > biggest_volume) {
			biggest_volume = volume;
			biggest_entity = entity;
		}
	}
	if (!_main_entity)
		_main_entity = biggest_entity;
	_box = _main_entity->getWorldBoundingBox(true);
	const float height = _box.getSize().y;
	_scale = Ogre::Vector3(_height * _scaling_factor / height);
	//_node->scale(_scale);	
	_node->translate(_node_offset);
	_node->setInitialState();
	_node->scale(_scale);
	//hide secondary entities
	for (int i = 0; i < _entities.size(); i++)
		if (_indicator || _entities[i] != _main_entity)
			World::instance()->visibility_service()->hide_object(_entities[i]);
	//track main entity
	if (!_indicator) {
		World::instance()->_add_event_handler(_main_entity, this, false);
		World::instance()->visibility_service()->track_entity(_main_entity);
	}
	//title
	if (_title_screen)
		_create_title_node();
	//first init
	_init_state();
	return true;
}

void Icon::_reset()
{
	if (_node) {
		_node->resetToInitialState();		
		_node->scale(_scale);
	}
}

void Icon::set_height(float height)
{
	if (height <= 0.00001f || _height == height)
		return;
	_height = height;
	if (_node) {
		_scale = Ogre::Vector3(_height * _scaling_factor / _box.getSize().y);
		_node->scale(_scale / _node->getScale());
	}
}

Ogre::Vector3 Icon::get_size(bool scaled)
{
	if (!_check_entities())
		return Ogre::Vector3::ZERO;
	const float inv_scaling_factor = scaled ? 1.0f : (1.0f / _scaling_factor);
	return _box.getSize() * _scale * inv_scaling_factor;
}

void Icon::scale(float scaling_factor)
{
	if (_scaling_factor <= 0.00001f || _scaling_factor == scaling_factor)
		return;
	_scaling_factor = scaling_factor;
	if (_node) {
		_scale = Ogre::Vector3(_height * _scaling_factor / _box.getSize().y);
		_node->setScale(_scale);
	}
}

void Icon::_create_title_node()
{
	if (!_title_node) {
		_title_node = _parent_node->createChildSceneNode();
		_title_node->attachObject(_title_screen->entity());
		//_title_node->showBoundingBox(true);
		if (!is_visible())
			_parent_node->removeChild(_title_node);
	}
}

void Icon::set_title(const QString &title, const Ogre::Vector3 &offset, float scale, bool top)
{
	if (!_title_screen) {
		Ogre::Entity *title_entity = World::instance()->_get_scene_manager()->createEntity("icon_title_mesh");
		World::instance()->visibility_service()->hide_object(title_entity);
		_title_screen = World::instance()->screen_service()->create_title_screen(_name + "_screen", 
			QString::fromStdString(title_entity->getName()), QSize(256, 64));			
		_title_box = _title_screen->entity()->getWorldBoundingBox();
		if (_parent_node)
			_create_title_node();
	}
	_title_top = top;
	_title_offset = offset;
	_title_scale = scale;
	_title_screen->set_title(title);
}

void Icon::hide_title()
{
	if (_title_screen)
		_title_screen->hide();
}

void Icon::show_title()
{
	if (_title_screen)
		_title_screen->show();
}

void Icon::set_max_scale(float max_scale)
{
	if (max_scale >= 1) {
		_max_scale = max_scale;
		_scale_speed = (max_scale - 1) / _scale_duration;
	}
}

void Icon::set_auto_update(bool auto_update, int normal_scale_state, int max_scale_state)
{
	if (_auto_update == auto_update && _normal_scale_state == normal_scale_state && _max_scale_state == max_scale_state)
		return;
	if (auto_update) {
		_target_scale_time = -1;
		_target_scale = 1;
		_normal_scale_state = normal_scale_state;
		_max_scale_state = max_scale_state;
	}
	_auto_update = auto_update;
}