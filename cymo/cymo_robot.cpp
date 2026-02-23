//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
#include "OgreEntity.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_robot.h"

#include <QString>

namespace CYMO
{

	//RobotAnimation
	class RobotAnimation
	{
	public:
		RobotAnimation(Ogre::Entity *entity, const QString &animation_name, bool loop, float anim_time_over_real_time);
		virtual ~RobotAnimation();

	public:
		void create();
		void activate(bool active);
		void update(float elapsed_time);

	private:
		Ogre::AnimationState *_anim;
		float _anim_time_over_real_time;
		Ogre::Entity *_entity;
		const QString _name;		
		bool _loop;		
	};

}

using namespace CYMO;

//RobotAnimation
RobotAnimation::RobotAnimation(Ogre::Entity *entity, const QString &animation_name, bool loop, float anim_time_over_real_time) :
_anim(NULL),
_anim_time_over_real_time(anim_time_over_real_time),
_entity(entity),
_name(animation_name),
_loop(loop)
{
}

RobotAnimation::~RobotAnimation()
{
}

void RobotAnimation::create()
{
	_anim = _entity->getAnimationState(_name.toStdString());
	_anim->setLoop(_loop);
}

void RobotAnimation::activate(bool active)
{
	_anim->setEnabled(active);
}

void RobotAnimation::update(float elapsed_time)
{
	_anim->addTime(elapsed_time * _anim_time_over_real_time);
}

//Robot
Robot::Robot(Ogre::Entity *entity) :
_active(false),
_created(false),
_entity(entity),
_walk_speed(2.0)
{
	_spline.setAutoCalculate(false);
}

Robot::~Robot()
{
}

void Robot::activate(bool active)
{
	if (_active == active)
		return;
	if (active && !_created)
		_create();
	for (int i = 0; i < _animations.size(); i++)
		_animations[i]->activate(active);
	_active = active;
}

void Robot::add_animation(const QString &animation_name, bool loop, float anim_time_over_real_time)
{
	_animations.append(new RobotAnimation(_entity, animation_name, loop, anim_time_over_real_time));
}

void Robot::add_path_point(const Ogre::Vector3 &point)
{
	_spline.addPoint(point);
	const int point_count = _spline.getNumPoints();
	if (point_count == 1)
		_path_len = 0.0f;
	else 
		_path_len += (_spline.getPoint(point_count-1) - _spline.getPoint(point_count-2)).length();
}

void Robot::set_walk_speed(float meter_per_second)
{
	_walk_speed = meter_per_second;
}

void Robot::_create()
{
	//build animations
	for (int i = 0; i < _animations.size(); i++)
		_animations[i]->create();
	//build path
	if (_spline.getNumPoints()) //close the path
		_spline.addPoint(_spline.getPoint(0));
	_spline.recalcTangents();
	_path_time = 0.0;
	_created = true;
}

void Robot::_update(float elapsed_time)
{
	if (!_active)
		return;
	//update animations
	for (int i = 0; i < _animations.size(); i++)
		_animations[i]->update(elapsed_time);
	//update path
	_path_time += elapsed_time;
	float path_pos = (_path_time * _walk_speed) / _path_len;
	path_pos -= floor(path_pos);
	Ogre::SceneNode *scene_node = _entity->getParentSceneNode();
	Ogre::Vector3 last_pos = scene_node->getPosition();
	Ogre::Vector3 new_pos = _spline.interpolate(path_pos);	
	scene_node->setPosition(new_pos);
	Ogre::Vector3 direction = new_pos - last_pos;
	if (direction.length() > 0.001) { 
		scene_node->setDirection(direction, Ogre::Node::TS_PARENT, Ogre::Vector3::NEGATIVE_UNIT_X);
		scene_node->setFixedYawAxis(true);
	}
}
