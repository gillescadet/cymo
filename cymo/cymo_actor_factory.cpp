//Gilles Cadet (March 2010)

#include "cymo_actor_factory.h"

#include "cymo_actor.h"
#include "cymo_actor_basic_motion.h"
#include "cymo_actor_idle_motion.h"
#include "cymo_actor_look_motion.h"
#include "cymo_actor_move_back_motion.h"
#include "cymo_actor_move_side_motion.h"
#include "cymo_actor_point_out_motion.h"
#include "cymo_actor_sit_motion.h"
#include "cymo_actor_walk_motion.h"
#include "cymo_world.h"

#include <QStringList>
#include <QtDebug>

using namespace CYMO;

//ActorFactory

ActorFactory::ActorFactory()
{
}

ActorFactory::~ActorFactory()
{
}

Actor *ActorFactory::create_actor(const QString &name, bool master, const QStringList &mesh_names, const KeyValueList &material_names, float elevation, float scale_factor)
{
	return new Actor(name, master, mesh_names, material_names, elevation, scale_factor);
}

Actor *ActorFactory::create_actor(const QString &name, bool master, const QString &model)
{
	QStringList mesh_names;
	KeyValueList material_names;
	bool use_bob_meshes = false;
	bool use_bob_motions = false;
	if (model == "human") {
		mesh_names.append("human.mesh");
		use_bob_motions = true;
	}
	else if (model == "bob" || model == "bob1") {
		//materials
		material_names.insert("bob/hair", "bob/blond_hair");
		material_names.insert("human/eyecolor", "human/blue_eye");
		material_names.insert("human/skin", "human/white_skin");		
		material_names.insert("bob/shirt", "bob/blue_shirt");		
		material_names.insert("bob/bermuda", "bob/black_bermuda");		
		use_bob_meshes = true;		
	}
	else if (model == "bob2") {
		//materials
		material_names.insert("bob/hair", "bob/black_hair");
		material_names.insert("human/eyecolor", "human/brown_eye");
		material_names.insert("human/skin", "human/black_skin");		
		material_names.insert("bob/shirt", "bob/green_shirt");		
		material_names.insert("bob/bermuda", "bob/blue_bermuda");		
		use_bob_meshes = true;		
	}
	if (use_bob_meshes) {
		//meshes
		mesh_names.append("bob_feet3.mesh");
		mesh_names.append("bob_legs3.mesh");
		mesh_names.append("bob_torso3posed.mesh");
		mesh_names.append("bob_hands2.mesh");		
		mesh_names.append("bob_head3.mesh");
		mesh_names.append("bob_hair2.mesh");
		mesh_names.append("bob_feet3.mesh");
		use_bob_motions = true;
	}
	if (use_bob_motions) {
		Actor *actor = new Actor(name, master, mesh_names, material_names, 0.819, 0.1);
		actor->set_motion(create_motion(actor, "bob/idle"));
		actor->set_motion(create_motion(actor, "bob/move_back"));
		actor->set_motion(create_motion(actor, "bob/move_left"));
		actor->set_motion(create_motion(actor, "bob/move_right"));
		actor->set_motion(create_motion(actor, "bob/sit_down"));
		actor->set_motion(create_motion(actor, "bob/sit_idle"));
		actor->set_motion(create_motion(actor, "bob/walk"));
		actor->set_hand_bone("Hand_R");
		actor->set_head_bone("Head");
		return actor;
	}
	qWarning() << "[ActorFactory::create_actor] model " + model + " is not supported for " + name; 
	return NULL;
}

ActorMotion *ActorFactory::create_motion(Actor *actor, const QString &name, ActorMotion *parent)
{
	if (name == "empty/look") {
		ActorLookMotion *look_motion = new ActorLookMotion(actor, name, parent);
		_motions.append(look_motion);
		return look_motion;
	}
	if (name == "bob/idle") {
		ActorIdleMotion *idle_motion = new ActorIdleMotion(actor, name, AMT_IDLE, parent);
		idle_motion->set_idle_base_motion("bob/idle_base");
		idle_motion->set_idle_top_motion("bob/idle_top");
		idle_motion->set_idle_head_motion("bob/idle_head");
		idle_motion->set_look_motion("bob/look");
		idle_motion->set_point_out_motion("bob/point_out");
		_motions.append(idle_motion);
		return idle_motion;
	}
	if (name == "bob/idle_base") {
		ActorBasicMotion *basic_motion = new ActorBasicMotion(actor, name, parent);
		basic_motion->add_animation("idle_base");
		_motions.append(basic_motion);
		return basic_motion;
	}
	if (name == "bob/idle_top") {
		ActorBasicMotion *basic_motion = new ActorBasicMotion(actor, name, parent);
		basic_motion->add_animation("idle_top");
		_motions.append(basic_motion);
		return basic_motion;
	}
	if (name == "bob/idle_head") {
		ActorBasicMotion *basic_motion = new ActorBasicMotion(actor, name, parent);
		basic_motion->add_animation("idle_head");
		_motions.append(basic_motion);
		return basic_motion;
	}
	if (name == "bob/look") {
		ActorLookMotion *look_motion = new ActorLookMotion(actor, name, parent);
		look_motion->set_horizontal_animation("look_u");
		look_motion->set_vertical_animation("look_v");
		_motions.append(look_motion);
		return look_motion;
	}
	if (name == "bob/move_back") {
		ActorMoveMotionParams params;
		params.min_distance = 0.1f;
		params.min_speed = 0.4f;
		params.max_speed = 0.6f;
		params.turn_speed = 0.4f;
		params.acceleration = 8.0f;
		params.rotation_speed = 0;
		params.animation_speed = 0.84f;
		ActorMoveBackMotion *move_back_motion = new ActorMoveBackMotion(actor, name, params, parent);
		move_back_motion->add_animation("walk_base2");
		move_back_motion->add_animation("walk_top2");
		move_back_motion->reverse(true);
		_motions.append(move_back_motion);
		return move_back_motion;
	}
	if (name == "bob/move_left" || name == "bob/move_right") {
		ActorMoveMotionParams params;
		params.min_distance = 0.1f;
		params.min_speed = 0.4f;
		params.max_speed = 0.6f;
		params.turn_speed = 0.4f;
		params.acceleration = 8.0f;
		params.rotation_speed = 0;
		params.animation_speed = 0.3f;
		ActorMoveSideMotion *move_side_motion;
		if (name == "bob/move_right") {
			move_side_motion = new ActorMoveSideMotion(actor, name, params, AMT_MOVE_RIGHT, parent);
			move_side_motion->add_animation("base_side_step");
			move_side_motion->add_animation("top_side_step");
		}
		else {
			move_side_motion = new ActorMoveSideMotion(actor, name, params, AMT_MOVE_LEFT, parent);
			move_side_motion->add_animation("base_side_step2");
			move_side_motion->add_animation("top_side_step2");
			move_side_motion->reverse(true);
		}
		_motions.append(move_side_motion);
		return move_side_motion;
	}
	if (name == "bob/point_out") {
		ActorPointOutMotion *point_out_motion = new ActorPointOutMotion(actor, name, parent);		
		point_out_motion->set_horizontal_animation("finger_h");
		point_out_motion->set_vertical_animation("finger_v2");
		point_out_motion->add_animation("hand_right_index");
		point_out_motion->add_animation("arm_left_idle");
		point_out_motion->add_particle_system("ShowLine1");
		point_out_motion->add_particle_system("ShowLine2");
		_motions.append(point_out_motion);
		return point_out_motion;
	}
	if (name == "bob/sit_down") {
		ActorSitMotion *sit_motion = new ActorSitMotion(actor, name, parent);
		sit_motion->add_animation("sit_down");
		_motions.append(sit_motion);
		return sit_motion;
	}
	if (name == "bob/sit_idle") {
		ActorIdleMotion *idle_motion = new ActorIdleMotion(actor, name, AMT_SIT_IDLE, parent);		
		idle_motion->set_idle_base_motion("bob/sit_idle_base");
		idle_motion->set_idle_top_motion("bob/sit_idle_top");
		idle_motion->set_idle_head_motion("bob/idle_head");
		idle_motion->set_look_motion("bob/look");
		idle_motion->set_point_out_motion("bob/point_out");
		_motions.append(idle_motion);
		return idle_motion;
	}
	if (name == "bob/sit_idle_base") {
		ActorBasicMotion *basic_motion = new ActorBasicMotion(actor, name, parent);
		basic_motion->add_animation("sit_idle_base");
		_motions.append(basic_motion);
		return basic_motion;
	}
	if (name == "bob/sit_idle_top") {
		ActorBasicMotion *basic_motion = new ActorBasicMotion(actor, name, parent);
		basic_motion->add_animation("sit_idle_top");
		_motions.append(basic_motion);
		return basic_motion;
	}
	if (name == "bob/walk") {
		ActorMoveMotionParams params;
		params.min_distance = 0.25f;
		params.min_speed = 0.2f;
		params.max_speed = 1.5f;
		params.turn_speed = 0.2f;
		params.acceleration = 8.0f;
		params.rotation_speed = 360;
		params.animation_speed = 0.84f;
		ActorWalkMotion *walk_motion = new ActorWalkMotion(actor, name, params, parent);
		walk_motion->add_animation("walk_base");
		walk_motion->add_animation("walk_top");
		walk_motion->add_animation("walk_head");
		_motions.append(walk_motion);
		return walk_motion;
	}
	qWarning() << "[ActorFactory::create_animation] " + name + " is not supported"; 
	return NULL;
}

void ActorFactory::destroy_motion(ActorMotion *animation)
{
	const int index = _motions.indexOf(animation);
	if (index >= 0) {
		_motions.remove(index);
		delete animation;
	}
}

void ActorFactory::destroy_actor(Actor *actor)
{
	delete actor;
}

void ActorFactory::get_weights(QVector<QPair<QString, float> > &weights)
{
	for (int i = 0; i < _motions.size(); i++)
		weights.append(QPair<QString, float>(_motions[i]->unique_name(), _motions[i]->get_weight()));
}