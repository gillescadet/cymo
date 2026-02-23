//Gilles Cadet (March 2010)

#ifndef CYMO_DOOR_H
#define CYMO_DOOR_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_replica.h"

#include <QString>

namespace Ogre
{
	class AnimationState;
	class Entity;
}

namespace CYMO
{
	enum DoorState
	{
		DS_CLOSED,
		DS_OPENING,
		DS_OPEN,
		DS_CLOSING
	};

	//Door
	class Door : public Replica
	{
	public:
		DoorState get_state();
		void update(float delta_time);
		void set_head_position(Ogre::Vector3 head_position);

	public: //overriden from Replica
		void synchronize(int timestamp);
	
	private:
		Door(Ogre::Entity *entity, QString animation, float opening_distance, float closing_time);
		virtual ~Door();

	private:
		void _close(float delta_time);
		void _open(float delta_time);
		void _set_state(DoorState state);
		void _signal_in_radius();

	private:
		Ogre::Entity *_entity;
		float _opening_distance2;
		float _closing_time;
		float _out_time;
		Ogre::AnimationState *_anim;
		Ogre::Vector3 _position;
		Ogre::Vector3 _head_position;
		Property<unsigned char> _property_in_radius;
		DoorState _state;
		bool _in_radius_received;

		friend class DoorService;
	};
}

#endif //CYMO_DOOR_H

