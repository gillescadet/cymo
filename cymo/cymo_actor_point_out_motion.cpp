//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
#include "OgreEntity.h"
#include "OgreParticleEmitter.h"
#include "OgreParticleSystem.h"
#include "OgreQuaternion.h"
#include "OgreManualObject.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_actor_point_out_motion.h"
#include "cymo_math3d.h"

#include "cymo_actor.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_world.h"

#include <QtDebug>

using namespace CYMO;

//ActorPointOutMotion

ActorPointOutMotion::ActorPointOutMotion(Actor *actor, const QString &name, ActorMotion *parent) : ActorMotion(actor, name, AMT_CHILD, parent)
{
	//particle
	_particle_node = _world->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();
	//add two empty slots for u an v animations
	_anims.append(NULL);
	_anims.append(NULL);
#ifdef DEBUG_DRAW_CYMO_ACTOR_POINT_OUT_MOTION
	_point_out_object = new Ogre::ManualObject("actor_point_out_motion" );
	World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode()->attachObject(_point_out_object);
#endif
}

ActorPointOutMotion::~ActorPointOutMotion()
{
	for (int i = 0; i < _particles.size(); i++)
		_world->_get_scene_manager()->destroyMovableObject(_particles[i]);
	_world->_get_scene_manager()->destroySceneNode(_particle_node);
#ifdef DEBUG_DRAW_CYMO_ACTOR_POINT_OUT_MOTION
	World::instance()->_get_scene_manager()->destroySceneNode(_point_out_object->getParentSceneNode());
	delete _point_out_object;
#endif
}

void ActorPointOutMotion::set_horizontal_animation(const QString &animation)
{
	Ogre::AnimationState *anim = add_animation(animation);
	_anims[0] = anim;
	_anims.pop_back();
}

void ActorPointOutMotion::set_vertical_animation(const QString &animation)
{
	Ogre::AnimationState *anim = add_animation(animation);
	_anims[1] = anim;
	_anims.pop_back();
}

void ActorPointOutMotion::_update(float elapsed_time, bool fade_out)
{	
	const Ogre::Vector3 hand_position = _actor->get_hand_position();
	const Ogre::Vector3 head_position = _actor->get_head_position(true);
	const Ogre::Vector3 target = _actor->get_look_target();
	Ogre::Vector3 target_direction = target - head_position;
	const float particle_len = target_direction.normalise() - 0.5f;
	//update anims
	Ogre::Vector2 angles = Math3d::get_angles_from_direction(target_direction, _actor->get_direction());
	for (int k = 0; k < 2; k++) {
		angles[k] = fmod(angles[k] + Ogre::Math::HALF_PI, Ogre::Math::TWO_PI);
		if (angles[k] > Ogre::Math::PI)
			angles[k] = angles[k] > Ogre::Math::PI + Ogre::Math::HALF_PI ? 0 : Ogre::Math::PI;
		_anims[k]->setTimePosition(angles[k] / Ogre::Math::PI * _anims[k]->getLength());
	}	
	//update particles
	if (get_weight() > 0.99f) {		
		_particle_node->setPosition(hand_position);
		_particle_node->lookAt(target, Ogre::Node::TS_WORLD);
		for (int i = 0; i < _particles.size(); i++) {
			for (int j = 0; j < _particles[i]->getNumEmitters(); j++) {
				Ogre::ParticleEmitter *emitter = _particles[i]->getEmitter(j);
				emitter->setTimeToLive(particle_len / emitter->getParticleVelocity());
			}			
		}
		_enable_particles();
	}
	else
		_disable_particles();
	//do other animations
	_add_time_to_anims(elapsed_time * _actor->animation_speed(), 2);
#ifdef DEBUG_DRAW_CYMO_ACTOR_POINT_OUT_MOTION
	_point_out_object->clear();
	_point_out_object->begin("", Ogre::RenderOperation::OT_LINE_LIST);
	_point_out_object->position(head_position);
	_point_out_object->position(head_position + _actor->get_look_direction());
	_point_out_object->position(hand_position);
	_point_out_object->position(hand_position + target_direction);
	_point_out_object->position(hand_position);
	_point_out_object->position(target);
	_point_out_object->end();
#endif	
}

void ActorPointOutMotion::_enable(bool enabled)
{
	ActorMotion::_enable(enabled);
	if (!_enabled)
		_disable_particles();			
}

void ActorPointOutMotion::_disable_particles()
{
	if (_particle_node->numAttachedObjects()) {
		for (int i = 0; i < _particles.size(); i++) {
			_particles[i]->setEmitting(false);
			_particles[i]->setVisible(false);
			_particles[i]->clear();
		}
		_particle_node->detachAllObjects();
	}
}

void ActorPointOutMotion::_enable_particles()
{
	if (!_particle_node->numAttachedObjects()) {
		for (int i = 0; i < _particles.size(); i++) {
			if (!_particles[i]->getVisible()) {
				_particle_node->attachObject(_particles[i]);
				_particles[i]->setEmitting(true);
				_particles[i]->setVisible(true);
			}
		}
	}
}

void ActorPointOutMotion::add_particle_system(const QString &particle_system_name)
{
	Ogre::ParticleSystem *particle_system = _world->_get_scene_manager()->createParticleSystem(
		QString(unique_name() + "_" + particle_system_name).toStdString(), particle_system_name.toStdString());
	particle_system->setEmitting(false);
	particle_system->setVisible(false);
	_particles.append(particle_system);
	World::instance()->visibility_service()->hide_object(particle_system);
}