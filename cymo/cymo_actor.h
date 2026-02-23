//Gilles Cadet (November 2009)

#ifndef CYMO_ACTOR_H
#define CYMO_ACTOR_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"
#include "cymo_actor_motion_type.h"
#include "cymo_ogre_datastream.h"
#include "cymo_replica.h"

#include <QHash>
#include <QSet>
#include <QString>
#include <QVector>

namespace Ogre
{
	class Entity;
	class SceneNode;
}

namespace CYMO
{

	class ActorMotion;
	class ActorMotionSet;	
	class ActorLookMotion;
	class ActorPointOutMotion;
	class ActorWalkMotion;
	class ActorService;
	class KeyValueList;
	class World;	

	//ActorState
	class ActorState
	{
	public:
		ActorState() : _motion_type(AMT_IDLE), _motion_state(0), _visible(false) {}
		ActorState(ActorMotionType motion_type, int motion_state, bool visible) : _motion_type(motion_type), _motion_state(motion_state), _visible(visible) {}

	public:
		const int data_value() const;
		int &data_ref();
		ActorMotionType motion_type() const { return (ActorMotionType)_motion_type; }
		const int motion_state() const { return (int)_motion_state; }
		const bool visible() const { return (bool)_visible; }		

	public:
		const ActorState &operator = (const ActorState &other) { data_ref() = other.data_value(); return *this; }
		bool operator != (const ActorState &other) const { return data_value() != other.data_value(); }

	public:
		const unsigned short _motion_type;
		const unsigned char _motion_state;
		const unsigned char _visible;
	};	

	//Actor
	class Actor : public Replica, public ActorMotionListener
	{
	public: //overriden from Replica
		void synchronize(int timestamp);

	public:							
		float animation_speed() const { return _anim_speed; }
		Ogre::SceneNode* get_base_node() { return _base_node; }
		Ogre::SceneNode* get_mesh_node() { return _mesh_node; }
		Ogre::Vector3 get_direction() const;		
		QStringList get_entities() const;		
		Ogre::Vector2 get_look_angles() const;
		Ogre::Vector3 get_look_direction() const;
		Ogre::Quaternion get_look_orientation() const;
		Ogre::Vector3 get_look_target() const;
		Ogre::Quaternion get_orientation() const;
		Ogre::Vector3 get_hand_position() const;
		Ogre::Vector3 get_head_position(bool precise) const;
		Ogre::Vector3 get_position() const;
		ActorMotion *get_motion_by_index(int index);
		ActorMotion *get_motion_by_type(ActorMotionType type) { return _motions.value(type, NULL); }
		int get_motion_count();
		float get_speed();
		Ogre::AxisAlignedBox get_world_box(void) const;		
		void follow_path(QVector<Ogre::Vector3> *mid_points);
		void hide();
		bool is_idle() const;
		bool is_visible() const;
		void point_out(const Ogre::Vector3 &target);
		void look_to(const Ogre::Vector3 &target);
		void look_towards(const Ogre::Vector2 &angles);
		void look_towards(const Ogre::Vector3 &direction);
		int motion_state() const;
		ActorMotionType motion_type() const;
		void relax();
		void set_hand_bone(const QString &bone_name);
		void set_head_bone(const QString &bone_name);
		void set_speed(float speed);				
		Ogre::Vector2 clamp_look_angles(const Ogre::Vector2 &angles);
		void set_motion(ActorMotion *motion);
		void set_direction(const Ogre::Vector3 &direction);
		void set_ghost_mode(bool ghost_mode);
		void set_look_target(const Ogre::Vector3 &target);
		bool set_position(Ogre::Vector3 position, bool clamp_to_ground = true, bool check_walkable = false);
		void set_orientation(const Ogre::Quaternion &quaternion);
		void show();
		void sit(const Ogre::Vector3 &base, const Ogre::Vector3 &direction);
		void stand_up();
		void stop();
		void update(float elapsed_time);
		void yaw(Ogre::Radian angle);		
		void walk_to(Ogre::Vector3 target);		
		void walk_towards(Ogre::Vector3 direction);		
		void move_back();
		void move_left();
		void move_right();
		void teleport(const Ogre::Vector3 &to);
		void teleport(const Ogre::Vector3 &from, const Ogre::Vector3 &to);

	protected: //overriden from ActorMotionListener
		bool _on_target_reached(ActorMotion *motion, int state);
		
	private:
		Actor(const QString &name, bool master, const QStringList &mesh_names, const KeyValueList &material_names, float elevation = 0.0f, float scale_factor = 1.0f);
		virtual ~Actor();

	private: //property bag
		Property<Ogre::Vector3> _property_position;
		Property<Ogre::Quaternion> _property_orientation;
		Property<Ogre::Vector3> _property_target;
		Property<float> _property_speed;
		Property<ActorState> _property_state;

	private:
		void _follow_path(QVector<Ogre::Vector3> *mid_points);
		void _change_motion_state();
		void _change_motion_type();
		bool _start_motion(ActorMotionType motion_type, int motion_state = 0);
		void _walk_to(Ogre::Vector3 target);
		void _walk_towards(Ogre::Vector3 direction);
		Ogre::AnimationState *_get_unique_animation_state(QString animation_name);
		
	private:
		World *_world;
		Ogre::Entity *_main_entity;	
		QVector<Ogre::Entity *> _entities;
		Ogre::Bone *_hand_bone;
		Ogre::Bone *_head_bone;
		Ogre::SceneNode *_base_node;
		Ogre::SceneNode *_mesh_node;
		QHash<ActorMotionType, ActorMotion *> _motions;
		Ogre::Real _anim_speed;		
		ActorMotionSet *_motion_set;
		Ogre::Vector3 _sit_target;
		Ogre::Vector3 _sit_direction;
		int _sit_state;
		Ogre::Vector3 _teleport_from;
		Ogre::Vector3 _teleport_to;
		int _teleport_state;
		const float _min_hangle;
		const float _max_hangle;
		const float _min_vangle;
		const float _max_vangle;
		float _position_update_time;
		ActorState _actor_state;
		QSet<Ogre::AnimationState *> _animation_states;
		Ogre::Vector3 _last_position;
		Ogre::Vector3 _last_direction;
		QHash<Ogre::SubEntity *, QString> _sub_entities_materials;
		bool _ghost_mode;

		friend class ActorFactory;
		friend class ActorMotion;
	};

}

QDataStream &operator<<(QDataStream& stream, const CYMO::ActorState& state);
QDataStream &operator>>(QDataStream& stream, CYMO::ActorState& state);

#endif //CYMO_ACTOR_H