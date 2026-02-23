//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
#include "OgreEntity.h"
#include "OgreManualObject.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_actor_look_motion.h"
#include "cymo_math3d.h"

#include "cymo_actor.h"
#include "cymo_world.h"

#include <QtDebug>

using namespace CYMO;

//ActorLookMotion

ActorLookMotion::ActorLookMotion(Actor *actor, const QString &name, ActorMotion *parent) : ActorMotion(actor, name, AMT_CHILD, parent)
{
	//add two empty slots for u an v animations
	_anims.append(NULL);
	_anims.append(NULL);
#ifdef DEBUG_DRAW_CYMO_ACTOR_LOOK_MOTION
	_look_object = new Ogre::ManualObject("actor_look_motion" );
	World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode()->attachObject(_look_object);
#endif

}

ActorLookMotion::~ActorLookMotion()
{
#ifdef DEBUG_DRAW_CYMO_ACTOR_LOOK_MOTION
	World::instance()->_get_scene_manager()->destroySceneNode(_look_object->getParentSceneNode());
	delete _look_object;
#endif
}

void ActorLookMotion::set_horizontal_animation(const QString &animation)
{
	Ogre::AnimationState *anim = add_animation(animation);
	_anims[0] = anim;
	_anims.pop_back();
}

void ActorLookMotion::set_vertical_animation(const QString &animation)
{
	Ogre::AnimationState *anim = add_animation(animation);
	_anims[1] = anim;
	_anims.pop_back();
}

void ActorLookMotion::_enable(bool enabled)
{
	ActorMotion::_enable(enabled);
	_last_angles[0] = FLT_MAX;
	_last_angles[1] = FLT_MAX;
}

void ActorLookMotion::_update(float elapsed_time, bool fade_out)
{
	Ogre::Vector2 angles = _actor->get_look_angles();
	for (int k = 0; k < 2; k++) {
		angles[k] = fmod(angles[k] + Ogre::Math::HALF_PI, Ogre::Math::TWO_PI);
		if (angles[k] > Ogre::Math::PI)
			angles[k] = angles[k] > Ogre::Math::PI + Ogre::Math::HALF_PI ? 0 : Ogre::Math::PI;
		if (_last_angles[k] == FLT_MAX)
			_last_angles[k] = angles[k];
		else
			_last_angles[k] = Math3d::lerp_angles(_last_angles[k], angles[k], 0.2f);
		_anims[k]->setTimePosition(_last_angles[k] / Ogre::Math::PI * _anims[k]->getLength());
	}	
#ifdef DEBUG_DRAW_CYMO_ACTOR_LOOK_MOTION
	_look_object->clear();
	_look_object->begin("", Ogre::RenderOperation::OT_LINE_LIST);
	_look_object->position(_actor->get_head_position(true));
	_look_object->position(_actor->get_head_position(true) + _actor->get_look_direction());
	_look_object->end();
#endif
	_add_time_to_anims(elapsed_time * _actor->animation_speed(), 2);
}