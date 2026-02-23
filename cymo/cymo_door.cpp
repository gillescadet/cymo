//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
#include "OgreEntity.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_door.h"

using namespace CYMO;

//Door

Door::Door(Ogre::Entity *entity, QString animation, float opening_distance, float closing_time) : Replica(QString::fromStdString(entity->getName()), true, true),
_entity(entity), 
_opening_distance2(opening_distance * opening_distance),
_closing_time(closing_time),
_in_radius_received(false)
{
	_position = _entity->getParentSceneNode()->_getDerivedPosition();
	_anim = _entity->getAnimationState(animation.toStdString());	
	_anim->setLoop(false);
	add(_property_in_radius);
	_property_in_radius.set(0);
	_set_state(DS_CLOSED);
}

Door::~Door()
{
}

void Door::set_head_position(Ogre::Vector3 head_position)
{
	_head_position = head_position;
}

void Door::update(float delta_time)
{
	const bool in_radius = _position.squaredDistance(_head_position) <= _opening_distance2;
	if (in_radius)
		_signal_in_radius();
	if (in_radius || _in_radius_received) { //need to open
		if (get_state() != DS_OPEN)
			_open(delta_time);
		_out_time = 0.0f;			
		_in_radius_received = false;
	}
	else {
		if (_out_time > _closing_time) { //it's time to close
			if (get_state() != DS_CLOSED)
				_close(delta_time);
		}
		else
			_out_time += delta_time;
	}
}

void Door::_close(float delta_time)
{
	if (_anim->getTimePosition() - delta_time <= 0.0f) {
		_anim->setTimePosition(0.0);
		_anim->setEnabled(false);
		_set_state(DS_CLOSED);
	}
	else {
		_anim->addTime(-delta_time);
		_set_state(DS_CLOSING);
	}
}

void Door::_open(float delta_time)
{
	if (_anim->getTimePosition() + delta_time >= _anim->getLength()) {
		_anim->setTimePosition(_anim->getLength());
		_set_state(DS_OPEN);
	}
	else {
		if (!_anim->getEnabled())
			_anim->setEnabled(true);
		_anim->addTime(delta_time);
		_set_state(DS_OPENING);
	}
}

void Door::synchronize(int timestamp)
{
	_in_radius_received = true;
}

DoorState Door::get_state()
{
	return _state;
}

void Door::_set_state(DoorState state)
{
	_state = state;
}

void Door::_signal_in_radius()
{
	_property_in_radius.touch();
}