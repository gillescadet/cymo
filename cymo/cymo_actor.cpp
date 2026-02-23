//Gilles Cadet (November 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCommon.h"
#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreMeshManager.h"
#include "OgreSceneManager.h"
#include "OgreTagPoint.h"
//OGRE_END

#include "cymo_actor.h"

#include "cymo_actor_motion.h"
#include "cymo_actor_motion_set.h"
#include "cymo_actor_idle_motion.h"
#include "cymo_actor_look_motion.h"
#include "cymo_actor_move_back_motion.h"
#include "cymo_actor_move_side_motion.h"
#include "cymo_actor_point_out_motion.h"
#include "cymo_actor_sit_motion.h"
#include "cymo_actor_walk_motion.h"
#include "cymo_ground_service_interface.h"
#include "cymo_key_value_list.h"
#include "cymo_math3d.h"
#include "cymo_navigation.h"
#include "cymo_system.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_world.h"

#include <QStringList>
#include <QtDebug>

//#define DEBUG_CYMO_ACTOR

#define CYMO_ACTOR_ANIMATION_SPEED		1.0f
#define CYMO_ACTOR_MOTION_FADE_SPEED	4.0f
#define CYMO_ACTOR_HLOOK_ANGLE_MAX		80
#define CYMO_ACTOR_HLOOK_ANGLE_MIN		-CYMO_ACTOR_HLOOK_ANGLE_MAX
#define CYMO_ACTOR_VLOOK_ANGLE_MAX		60
#define CYMO_ACTOR_VLOOK_ANGLE_MIN		-CYMO_ACTOR_VLOOK_ANGLE_MAX

using namespace CYMO;

//ActorState

const int ActorState::data_value() const
{
	return *((int *)&_motion_type);
}

int &ActorState::data_ref()
{
	return *((int *)&_motion_type);
}

QDataStream &operator<<(QDataStream& stream, const ActorState& state)
{
	stream << state.data_value();
	return stream;
}

QDataStream &operator>>(QDataStream& stream, ActorState& state)
{
	stream >> state.data_ref();
	return stream;
}

//Actor
Actor::Actor(const QString &name, bool master, const QStringList &mesh_names, const KeyValueList &material_names, float elevation, float scale_factor) : Replica(name, master, !master),
_min_hangle(Ogre::Radian(Ogre::Degree(CYMO_ACTOR_HLOOK_ANGLE_MIN)).valueRadians()),
_max_hangle(Ogre::Radian(Ogre::Degree(CYMO_ACTOR_HLOOK_ANGLE_MAX)).valueRadians()),
_min_vangle(Ogre::Radian(Ogre::Degree(CYMO_ACTOR_VLOOK_ANGLE_MIN)).valueRadians()),
_max_vangle(Ogre::Radian(Ogre::Degree(CYMO_ACTOR_VLOOK_ANGLE_MAX)).valueRadians()),
_anim_speed(CYMO_ACTOR_ANIMATION_SPEED), 
_motion_set(new ActorMotionSet(name, CYMO_ACTOR_MOTION_FADE_SPEED)), 
_sit_state(0),
_teleport_state(0),
_hand_bone(NULL),
_head_bone(NULL),
_position_update_time(-1),
_last_direction(Ogre::Vector3::ZERO),
_ghost_mode(false)
{
	_world = World::instance();
	//create entities
	
	for (int i = 0; i < mesh_names.size(); i++) {
		QString entity_name(name + "_mesh#" + qNum(i) + "_entity");
		const QString mesh_name = mesh_names[i];
		Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load(mesh_name.toStdString(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);		
#if 0 //force cause we don't no the real material wich will be used and cause bodies always have uv
		if (_world->_mesh_has_normal_map(mesh_name)) 
#endif
		{
			qDebug() << "[Actor::Actor] Mesh " + mesh_name + " has normal map";
			unsigned short src, dest;
			if (!mesh->suggestTangentVectorBuildParams(Ogre::VES_TANGENT, src, dest)) {
				qDebug() << "[Actor::Actor] Build tangent vectors for mesh " + mesh_name;
				mesh->buildTangentVectors(Ogre::VES_TANGENT, src, dest);
			}
		}
		Ogre::Entity *entity = _world->_get_scene_manager()->createEntity(entity_name.toStdString(), mesh_name.toStdString());
		_entities.append(entity);
		if (i == 0)
			_main_entity = entity;			
		else
			_main_entity->shareSkeletonInstanceWith(entity);		
		for (int j = 0; j < entity->getNumSubEntities(); j++) {
			Ogre::SubEntity *sub_entity = entity->getSubEntity(j);
			const QString new_material_name = material_names.value(QString::fromStdString(sub_entity->getMaterialName()));
			if (!new_material_name.isEmpty())
				sub_entity->setMaterialName(new_material_name.toStdString()); //replace material
			//save material
			_sub_entities_materials.insert(sub_entity, QString::fromStdString(sub_entity->getMaterialName()));
		}
		if (master)
			World::instance()->visibility_service()->hide_object(entity);
	}
	//get skeleton
	Ogre::SkeletonInstance *skeleton = _main_entity->getSkeleton();
	skeleton->setBlendMode(Ogre::ANIMBLEND_CUMULATIVE);
	//create scene node and attach entities
	_base_node = _world->_get_scene_manager()->getRootSceneNode()->createChildSceneNode(name.toStdString() + "_node");
	_mesh_node = _base_node->createChildSceneNode();
	for (int i = 0; i < _entities.size(); i++)
		_mesh_node->attachObject(_entities[i]);	
	_mesh_node->translate(0, elevation, 0);
	_mesh_node->scale(Ogre::Vector3(scale_factor));			
	_mesh_node->setFixedYawAxis(true);
	//properties	
	add(_property_position);
	add(_property_target);
	add(_property_orientation);
	add(_property_speed);
	add(_property_state);
	_property_position.set(_base_node->getPosition());
	_property_target.set(Ogre::Vector3::ZERO);
	_property_orientation.set(_mesh_node->getOrientation());
	_property_speed.set(0.0f);	
	_actor_state = ActorState(AMT_IDLE, 0, false);
	_property_state.set(_actor_state);	
	_change_motion_type();
}

Actor::~Actor()
{
	_base_node->detachAllObjects();
	_world->_get_scene_manager()->getRootSceneNode()->removeAndDestroyChild(name().toStdString() + "_node");
	for (int i = 0; i < _entities.size(); i++)
		_world->_get_scene_manager()->destroyEntity(_entities[i]);
	delete _motion_set;
}

void Actor::follow_path(QVector<Ogre::Vector3> *mid_points)
{
	if (motion_type() & (AMT_SIT | AMT_SIT_IDLE)) {
		EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
		EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	}
	_sit_state = 0;
	_teleport_state = 0;
	_follow_path(mid_points);
}

void Actor::_follow_path(QVector<Ogre::Vector3> *mid_points)
{
	ActorWalkMotion *walk_motion = static_cast<ActorWalkMotion *>(_motions[AMT_WALK]);
	if (!walk_motion)
		return;
	const bool anim_started = _start_motion(AMT_WALK);
	walk_motion->set_path(mid_points, anim_started);
}

void Actor::walk_to(Ogre::Vector3 target)
{
	if (motion_type() & (AMT_SIT | AMT_SIT_IDLE)) {
		EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
		EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	}
	_sit_state = 0;
	_teleport_state = 0;
	_walk_to(target);
}

void Actor::_walk_to(Ogre::Vector3 target)
{
	Navigation *ground_navigation = World::instance()->ground_service()->get_navigation_by_point("ground", target);
	if (ground_navigation) {
		QVector<Ogre::Vector3> mid_points;
		ground_navigation->get_path(get_position(), target, &mid_points);
		if (mid_points.size()) {
			int not_optimised_path_size = mid_points.size();
			if (ground_navigation->optimise_path(&mid_points))				
				qDebug() << "[Actor::walk_to] path reduced from " + qNum(not_optimised_path_size) + " to " + qNum(mid_points.size()) + " points"; 
			_follow_path(&mid_points);
		}
	}
}

void Actor::walk_towards(Ogre::Vector3 direction)
{
	if (motion_type() & (AMT_SIT | AMT_SIT_IDLE)) {
		EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
		EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	}
	_sit_state = 0;
	_teleport_state = 0;	
	_walk_towards(direction);
}

void Actor::_walk_towards(Ogre::Vector3 direction)
{
	ActorWalkMotion *walk_motion = static_cast<ActorWalkMotion *>(_motions[AMT_WALK]);
	if (!walk_motion)
		return;
	direction.y = 0;
	direction.normalise();
	if ((_last_position - get_position()).squaredLength() < 0.00001f && (_last_direction - direction).squaredLength() < 0.00001f)
		return;
	_last_position = get_position();
	_last_direction = direction;
	QVector<Ogre::Vector3> target(1, get_position() + direction * walk_motion->params().min_distance * 2);
	const bool anim_started = _start_motion(AMT_WALK);
	walk_motion->set_path(&target, anim_started);
}

void Actor::move_back()
{
	if (motion_type() & (AMT_SIT | AMT_SIT_IDLE)) {
		EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
		EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	}
	ActorMoveBackMotion *move_back_motion = static_cast<ActorMoveBackMotion *>(_motions[AMT_MOVE_BACK]);
	if (!move_back_motion)
		return;
	QVector<Ogre::Vector3> target(1, get_position() - get_direction() * move_back_motion->params().min_distance * 2);
	const bool anim_started = _start_motion(AMT_MOVE_BACK);
	move_back_motion->set_path(&target, anim_started);
}

void Actor::move_left()
{
	if (motion_type() & (AMT_SIT | AMT_SIT_IDLE)) {
		EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
		EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	}
	ActorMoveSideMotion *move_side_motion = static_cast<ActorMoveSideMotion *>(_motions[AMT_MOVE_LEFT]);
	if (!move_side_motion)
		return;
	Ogre::Vector3 left = -get_direction().crossProduct(Ogre::Vector3::UNIT_Y);
	QVector<Ogre::Vector3> target(1, get_position() + left * move_side_motion->params().min_distance * 2);
	const bool anim_started = _start_motion(AMT_MOVE_LEFT);
	move_side_motion->set_path(&target, anim_started);
}

void Actor::move_right()
{
	if (motion_type() & (AMT_SIT | AMT_SIT_IDLE)) {
		EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
		EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	}
	ActorMoveSideMotion *move_side_motion = static_cast<ActorMoveSideMotion *>(_motions[AMT_MOVE_RIGHT]);
	if (!move_side_motion)
		return;
	Ogre::Vector3 right = get_direction().crossProduct(Ogre::Vector3::UNIT_Y);
	QVector<Ogre::Vector3> target(1, get_position() + right * move_side_motion->params().min_distance * 2);
	const bool anim_started = _start_motion(AMT_MOVE_RIGHT);
	move_side_motion->set_path(&target, anim_started);
}

void Actor::sit(const Ogre::Vector3 &target, const Ogre::Vector3 &direction)
{
	EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
	EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	_sit_target = target;
	_sit_direction = direction;	
	_teleport_state = 0;
	if (_sit_state < 2) {
		ActorWalkMotion *walk_motion = static_cast<ActorWalkMotion *>(_motions[AMT_WALK]);
		if (walk_motion) { //first walk to target
			Ogre::Vector3 horizontal_direction = get_position() - _sit_target;
			horizontal_direction.y = 0;
			if (horizontal_direction.length() > walk_motion->params().min_distance) { 
				_sit_state = 1;
				walk_motion->add_listener(this);
				_walk_to(target);
				return;
			}
		}
	}
	_sit_state = 0;
	ActorSitMotion *sit_motion = static_cast<ActorSitMotion *>(_motions[AMT_SIT]);
	if (!sit_motion)
		return;
	const bool anim_started = _start_motion(AMT_SIT);
	sit_motion->set_target(target, direction, anim_started);	
}

void Actor::teleport(const Ogre::Vector3 &to)
{
	EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
	EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	_sit_state = 0;
	_teleport_state = 0;
	stop();
	set_position(to);
}

void Actor::teleport(const Ogre::Vector3 &from, const Ogre::Vector3 &to)
{
	EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
	EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	_teleport_from = from;
	_teleport_to = to;
	_sit_state = 0;
	if (_teleport_state < 2) {
		ActorWalkMotion *walk_motion = static_cast<ActorWalkMotion *>(_motions[AMT_WALK]);
		if (walk_motion) { //first walk to from
			Ogre::Vector3 horizontal_direction = get_position() - _teleport_from;
			horizontal_direction.y = 0;
			if (horizontal_direction.length() > walk_motion->params().min_distance) { 
				_teleport_state = 1;
				walk_motion->add_listener(this);
				_walk_to(_teleport_from);
				return;
			}
		}
	}
	_teleport_state = 0;
	stop();
	set_position(to);
}

void Actor::stand_up()
{
	EventType change_camera_logic = EventManager::instance()->get_type("change_camera_logic");
	EventManager::instance()->enqueue_event(EventManager::instance()->create_event(change_camera_logic, KeyValueList("logic", "camera")));
	set_speed(0.0f);
	_start_motion(AMT_IDLE);
}

void Actor::stop()
{
	set_speed(0.0f);
	if (motion_type() & (AMT_SIT | AMT_SIT_IDLE))
		_start_motion(AMT_SIT_IDLE);
	else
		_start_motion(AMT_IDLE);
}

void Actor::update(float elapsed_time)
{
	if (is_visible()) {
		if (_position_update_time >= 0) {
			_position_update_time += elapsed_time;
			const Ogre::Vector3 position = _base_node->_getDerivedPosition();
			const Ogre::Vector3 target = get_position();
			if (_position_update_time < 1.0f && (position - target).length() < 5.0f) { //if not too late and not too far: interpolate position
				bool do_interpolation = true;
				if (motion_type() == AMT_WALK) { 
					ActorWalkMotion *walk_motion = static_cast<ActorWalkMotion *>(_motions[AMT_WALK]);
					if (walk_motion) { //use speed to get a smooth interpolation
						Ogre::Vector3 horizontal_direction = target - position;
						horizontal_direction.y = 0;
						const float target_len = horizontal_direction.normalise();
						const float step_len = _property_speed.get() * elapsed_time;
						if (step_len < target_len) { //interpolate
							Ogre::Vector3 new_position = position + horizontal_direction * step_len;
							new_position = _world->ground_service()->clamp_to_ground(new_position);
							_base_node->setPosition(new_position);				
							do_interpolation = false;
						}					
					}
				}
				if (do_interpolation) {
					Ogre::Vector3 new_position = position * 0.5f + target * 0.5f;
					if (motion_type() == AMT_WALK)
						new_position = _world->ground_service()->clamp_to_ground(new_position);
					_base_node->setPosition(new_position);
				}
			}
			else { //direct synchronization
				_base_node->setPosition(target);
				_position_update_time = -1;
			}
		}
		_motion_set->update(elapsed_time, false);	
	}
}

void Actor::_change_motion_type()
{
	//disable previous motion
	_motion_set->fade_out_all();
	const bool visible = is_visible();
	if (visible) { 
		ActorMotion *current_motion = _motions.value(motion_type());
		if (current_motion) //enable new motion 
			_motion_set->fade_in(current_motion);
	}
	_mesh_node->setVisible(visible);
}

void Actor::_change_motion_state()
{
	ActorMotion *current_motion = _motions.value(motion_type());
	if (current_motion) //enable new motion 
		current_motion->change_state(motion_state());
}

void Actor::synchronize(int timestamp)
{
	if (_property_position.updated())
		_position_update_time = 0.0f;
	if (_property_orientation.updated())
		_mesh_node->setOrientation(_property_orientation.get());
	if (_property_state.updated()) {
		if (_property_state.get().visible() != _actor_state.visible()) {
			if (_property_state.get().visible())
				show();
			else
				hide();
		}
		else
			_start_motion(_property_state.get().motion_type(), _property_state.get().motion_state());
	}
}

int Actor::motion_state() const
{
	return _actor_state.motion_state();
}

ActorMotionType Actor::motion_type() const
{
	return _actor_state.motion_type();
}

Ogre::AxisAlignedBox Actor::get_world_box(void) const
{
	Ogre::AxisAlignedBox box;
	for (int i = 0; i < _entities.size(); i++)
		box.merge(_entities[i]->getWorldBoundingBox(true));
	return box;
}

void Actor::hide()
{
	if (!is_visible())
		return;
	_actor_state = ActorState(_actor_state.motion_type(), _actor_state.motion_state(), false);
	_property_state.set(_actor_state);
	_change_motion_type();
}

void Actor::show()
{
	if (is_visible())
		return;
	_actor_state = ActorState(_actor_state.motion_type(), _actor_state.motion_state(), true);	
	_property_state.set(_actor_state);
	_change_motion_type();
}

bool Actor::set_position(Ogre::Vector3 position, bool clamp_to_ground, bool check_walkable)
{
	if (clamp_to_ground)
		position = _world->ground_service()->clamp_to_ground(position);
	if (check_walkable && !World::instance()->ground_service()->is_walkable_point(position))
		return false;
	_base_node->setPosition(position);
	_property_position.set(position);
	return true;
}

Ogre::Vector2 Actor::clamp_look_angles(const Ogre::Vector2 &angles)
{
	Ogre::Vector2 clamped_angles;
	clamped_angles.x = Math3d::clamp_angle_to_range(angles.x, _min_hangle, _max_hangle);
	clamped_angles.y = Math3d::clamp_angle_to_range(angles.y, _min_vangle, _max_vangle);
	return clamped_angles;
}

void Actor::set_look_target(const Ogre::Vector3 &target)
{
	Ogre::Vector3 look_direction = (target - get_head_position(true));
	const float target_distance = look_direction.normalise();	
	if (target_distance > 0.00001f) {
		Ogre::Vector2 look_angles = Math3d::get_angles_from_direction(look_direction, get_direction());
		Ogre::Vector2 clamped_angles = clamp_look_angles(look_angles);
		if (clamped_angles == look_angles)
			_property_target.set(target);
		else {
			look_direction = Math3d::get_direction_from_angles(clamped_angles, get_direction());
			_property_target.set(get_head_position(true) + look_direction * target_distance);
		}
	}
}

void Actor::set_orientation(const Ogre::Quaternion &quaternion)
{
	_mesh_node->setOrientation(quaternion);
	_property_orientation.set(quaternion);
}

void Actor::set_motion(ActorMotion *motion)
{
	_motions[motion->type()] = motion;
}

void Actor::set_direction(const Ogre::Vector3 &direction)
{
	Ogre::Vector3 dir = direction;
	dir.y = 0;
	dir.normalise();
	_mesh_node->setDirection(dir, Ogre::Node::TS_WORLD, Ogre::Vector3::UNIT_Z);
	_property_orientation.set(_mesh_node->getOrientation());
}

bool Actor::is_idle() const
{
	return motion_type() & (AMT_IDLE | AMT_SIT_IDLE);
}

bool Actor::is_visible() const
{
	return _actor_state.visible();
}

Ogre::Vector3 Actor::get_direction() const
{
	return _property_orientation.get().zAxis();
}

Ogre::Vector3 Actor::get_look_direction() const
{
	Ogre::Vector3 look_direction = (get_look_target() - get_head_position(true));
	look_direction.normalise();
	return look_direction;
}

Ogre::Quaternion Actor::get_look_orientation() const
{
	return Math3d::get_orientation_from_direction(get_look_direction(), get_direction());
}

Ogre::Vector2 Actor::get_look_angles() const
{
	return Math3d::get_angles_from_direction(get_look_direction(), get_direction());
}

Ogre::Vector3 Actor::get_look_target() const
{
	return _property_target.get();
}

Ogre::Quaternion Actor::get_orientation() const
{
	return _property_orientation.get();
}

Ogre::Vector3 Actor::get_hand_position() const
{
	if (_hand_bone)
		return _mesh_node->convertLocalToWorldPosition(_hand_bone->_getDerivedPosition());
	return get_position() + Ogre::Vector3(0, 0.8f, 0);
}

Ogre::Vector3 Actor::get_head_position(bool precise) const
{
	const Ogre::Vector3 cur_position = get_position();
	float x = cur_position.x;
	float y = cur_position.y + 1.6f;
	float z = cur_position.z;
#if 1
	if (precise && _head_bone) {
		const Ogre::Vector3 head_position = _mesh_node->convertLocalToWorldPosition(_head_bone->_getDerivedPosition());
		y = head_position.y;
		//z = head_position.z;
	}
#endif
	return Ogre::Vector3(x, y, z);
}

Ogre::Vector3 Actor::get_position() const
{
	return _property_position.get();
}

void Actor::yaw(Ogre::Radian angle)
{
	_mesh_node->yaw(angle);
	_property_orientation.set(_mesh_node->getOrientation());
}

void Actor::set_hand_bone(const QString &hand_bone_name)
{
	Ogre::SkeletonInstance *skeleton = _main_entity->getSkeleton();
	_hand_bone = skeleton->getBone(hand_bone_name.toStdString());
}

void Actor::set_head_bone(const QString &head_bone_name)
{
	Ogre::SkeletonInstance *skeleton = _main_entity->getSkeleton();
	_head_bone = skeleton->getBone(head_bone_name.toStdString());
}

bool Actor::_start_motion(ActorMotionType motion_type, int motion_state)
{
	bool anim_started = false;
	const bool type_change = _actor_state.motion_type() != motion_type;
	const bool state_change = _actor_state.motion_state() != motion_state;
	if (type_change || state_change) {
		_actor_state = ActorState(motion_type, motion_state, _actor_state.visible());
		_property_state.set(_actor_state);
		if (type_change) {
			_change_motion_type();
			anim_started = true;
		}
		else
			_change_motion_state();

	}
	return anim_started;
}

void Actor::point_out(const Ogre::Vector3 &target)
{
	if (target.dotProduct(get_direction()) - get_head_position(true).dotProduct(get_direction()) > 0.5) {
		ActorMotionType point_out_motion_type = motion_type() == AMT_SIT_IDLE ? AMT_SIT_IDLE : AMT_IDLE;
		ActorIdleMotion *idle_motion = static_cast<ActorIdleMotion *>(_motions[point_out_motion_type]);
		if (!idle_motion)
			return;		
		const bool anim_started = _start_motion(point_out_motion_type, 2);
		set_look_target(target);
		//idle_motion->track_point_out();
	}
	else
		relax();
}

void Actor::look_to(const Ogre::Vector3 &target)
{	
	if (target.dotProduct(get_direction()) - get_head_position(true).dotProduct(get_direction()) > 0.5) {
		ActorMotionType look_motion_type = motion_type() == AMT_SIT_IDLE ? AMT_SIT_IDLE : AMT_IDLE;
		ActorIdleMotion *idle_motion = static_cast<ActorIdleMotion *>(_motions[look_motion_type]);
		if (!idle_motion)
			return;		
		const bool anim_started = _start_motion(look_motion_type, 1);
		set_look_target(target);
		//idle_motion->track_look();	
	}
	else
		relax();
}

void Actor::look_towards(const Ogre::Vector2 &angles)
{
	Ogre::Vector2 clamped_angles = clamp_look_angles(angles);
	Ogre::Vector3 look_direction = Math3d::get_direction_from_angles(angles, get_direction());
	look_towards(look_direction);
}

void Actor::look_towards(const Ogre::Vector3 &direction)
{
	Ogre::Vector3 target_direction = direction;
	if (target_direction.normalise() > 0.00001f)
		look_to(get_head_position(true) + direction);
}

ActorMotion *Actor::get_motion_by_index(int index)
{
	if (index < 0 || index >= _motions.size())
		return NULL;
	for (QHash<ActorMotionType, ActorMotion *>::Iterator it = _motions.begin(); it != _motions.end(); ++it) {
		if (index == 0)
			return it.value();
		index--;
	}
	return NULL; //not possible but someone says "not all control paths return a value"
}

int Actor::get_motion_count()
{
	return _motions.size();
}

bool Actor::_on_target_reached(ActorMotion *motion, int state)
{
	if (_sit_state == 1) {				
		_sit_state = 2;
		sit(_sit_target, _sit_direction);
		return true;
	}
	if (_teleport_state == 1) {
		_teleport_state = 2;
		teleport(_teleport_from, _teleport_to);
		return true;
	}
	return false;
}

void Actor::relax()
{
	ActorMotionType relax_motion_type = motion_type() == AMT_SIT_IDLE ? AMT_SIT_IDLE : AMT_IDLE;
	ActorIdleMotion *idle_motion = static_cast<ActorIdleMotion *>(_motions[relax_motion_type]);
	if (!idle_motion)
		return;		
	const bool anim_started = _start_motion(relax_motion_type);
	//idle_motion->relax();
}

float Actor::get_speed()
{
	return _property_speed.get();
}

void Actor::set_speed(float speed)
{
	_property_speed.set(speed);
}

Ogre::AnimationState *Actor::_get_unique_animation_state(QString animation_name)
{
	if (!_main_entity)
		return NULL;
	Ogre::AnimationState *anim_state = _main_entity->getAnimationState(animation_name.toStdString());
	if (!anim_state)
		return NULL;
	if (_animation_states.contains(anim_state))
		qWarning() << "[Actor::_get_unique_animation_state] multiple uses of animation " + animation_name; 
	_animation_states.insert(anim_state);
	return anim_state;
}

void Actor::set_ghost_mode(bool ghost_mode)
{
	if (ghost_mode == _ghost_mode)
		return;
	_ghost_mode = ghost_mode;
	for (int i = 0; i < _entities.size(); i++) {
		Ogre::Entity *entity = _entities[i];
		for (int j = 0; j < entity->getNumSubEntities(); j++) {
			Ogre::SubEntity *sub_entity = entity->getSubEntity(j);
			if (_ghost_mode)
				sub_entity->setMaterialName("actor_ghost");
			else
				sub_entity->setMaterialName(_sub_entities_materials.value(sub_entity, "").toStdString());
		}
	}	
}

QStringList Actor::get_entities() const
{
	QStringList entity_list;
	for (int i = 0; i < _entities.size(); i++)
		entity_list.append(QString::fromStdString(_entities[i]->getName()));
	return entity_list;
}