//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
#include "OgreEntity.h"
#include "OgreSceneNode.h"
//OGRE_BEGIN

#include "cymo_top_icon.h"
#include "cymo_title_screen.h"

#include <QEvent>

using namespace CYMO;

TopIcon::TopIcon(const QString &name, Ogre::SceneNode *node, bool indicator) : NodeIcon(name, node, indicator),
_anim(NULL),
_animable_entity(NULL)
{
}

TopIcon::~TopIcon()
{
}

void TopIcon::_init_state()
{
	if (!_animation_name.isEmpty()) {
		for (int i = 0; i < _entities.size(); i++) {
			Ogre::Entity *entity = _entities[i];
			Ogre::SceneNode *entity_node = entity->getParentSceneNode();
			if (entity->hasSkeleton() && 
				entity_node->getPosition() == Ogre::Vector3::ZERO &&
				entity_node->getOrientation() == Ogre::Quaternion::IDENTITY &&
				entity_node->getScale() == Ogre::Vector3::UNIT_SCALE) { //skeleton is valid only if there are no transformations
					if (_animable_entity)
						_animable_entity->shareSkeletonInstanceWith(entity);
					else
						_animable_entity = entity;
			}
		}
	}
	if (_animable_entity) {
		_anim = _animable_entity->getAnimationState(_animation_name.toStdString());
		_anim->setLoop(true);
		_anim->setEnabled(true);
		set_state(0);
	}
	//_node->rotate(Ogre::Vector3::UNIT_X, Ogre::Radian(0.5f), Ogre::Node::TS_WORLD);
}

void TopIcon::update(float delta_time)
{
	NodeIcon::update(delta_time);
	switch (get_state()) 
	{
		case 0:
			break;
		case 1:
		case 2:
		case 3:
		case 4:
			if (_anim)
				_anim->addTime(delta_time);
			break;
	}
}

void TopIcon::_on_set_state(int state)
{
	Ogre::Entity *main_entity = get_main_entity();	
	switch (state) 
	{
		case 0:
			set_auto_update(true);
			for (int i = 0; i < _entities.size(); i++) {
				Ogre::Entity *entity = _entities[i];
				if (entity == main_entity)
					entity->setMaterialName("top_icon_main_entity_state0");
				else
					entity->setMaterialName("top_icon_secondary_entity_state0");
			}
			hide_title();
			if (_anim)
				_anim->setTimePosition(0.0f);
			break;
		case 1:		
			set_auto_update(true, get_state());
			for (int i = 0; i < _entities.size(); i++) {
				Ogre::Entity *entity = _entities[i];
				if (entity == main_entity)
					entity->setMaterialName("top_icon_main_entity_state1");
				else
					entity->setMaterialName("top_icon_secondary_entity_state1");
			}			
			show_title();
			if (_anim)
				_anim->setTimePosition(0.0f);
			break;
		case 2:		
			set_auto_update(false);
			scale(get_max_scale());
			for (int i = 0; i < _entities.size(); i++) {
				Ogre::Entity *entity = _entities[i];
				if (entity == main_entity)
					entity->setMaterialName("top_icon_main_entity_state2");
				else
					entity->setMaterialName("top_icon_secondary_entity_state2");
			}			
			if (_anim)
				_anim->setTimePosition(0.0f);
			break;
		case 3:		
			set_auto_update(false);
			scale(get_max_scale());
			for (int i = 0; i < _entities.size(); i++) {
				Ogre::Entity *entity = _entities[i];
				if (entity == main_entity)
					entity->setMaterialName("top_icon_main_entity_state3");
				else
					entity->setMaterialName("top_icon_secondary_entity_state3");
			}			
			if (_anim)
				_anim->setTimePosition(0.0f);
			break;
		case 4:		
			set_auto_update(true, 4, 1);
			for (int i = 0; i < _entities.size(); i++) {
				Ogre::Entity *entity = _entities[i];
				if (entity == main_entity)
					entity->setMaterialName("top_icon_main_entity_state4");
				else
					entity->setMaterialName("top_icon_secondary_entity_state4");
			}			
			hide_title();
			if (_anim)
				_anim->setTimePosition(0.0f);
			break;
	}
}

void TopIcon::set_animation(const QString &animation)
{
	_animation_name = animation;	
}

bool TopIcon::event(QEvent* event)
{
	if (!is_auto_updated()) {
		switch (event->type()) 
		{
		case QEvent::Leave:
			{
				hide_title();
				break;
			}
		case QEvent::Enter:
			{
				show_title();
				break;
			}
		}
	}
	return NodeIcon::event(event);
}