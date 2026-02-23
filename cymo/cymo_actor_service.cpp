//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreManualObject.h"
#include "OgreMeshManager.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_actor_service.h"

#include "cymo_actor_factory.h"
#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_actor.h"
#include "cymo_ground_service_interface.h"
#include "cymo_group_service_interface.h"
#include "cymo_icon_manager.h"
#include "cymo_navigation.h"
#include "cymo_net_group.h"
#include "cymo_net_service_interface.h"
#include "cymo_node_template_manager.h"
#include "cymo_ogre_draw.h"
#include "cymo_replica_service_interface.h"
#include "cymo_screen_service_interface.h"
#include "cymo_title_screen.h"
#include "cymo_top_icon.h"
#include "cymo_world.h"
#include "cymo_system.h"
#include "cymo_zone.h"
#include "cymo_zone_manager.h"

#include <QStringList>
#include <QtDebug>
#include <QUuid>

#define CYMO_ACTOR_SERVICE_ICON_SIZE				0.5f
#define CYMO_ACTOR_SERVICE_ICON_MAX_SCALE			2.0f
#define CYMO_ACTOR_SERVICE_ICON_HEIGHT				0.25f
#define CYMO_ACTOR_SERVICE_LINE_WIDTH				0.10f
#define CYMO_ACTOR_SERVICE_ICON_DISTANCE			1.0f
#define CYMO_ACTOR_SERVICE_SHOW_INFO_DURATION		15.0f
#define CYMO_ACTOR_SERVICE_MAXIMUM_GROUP_DISTANCE	10.0f

//#define DEBUG_CYMO_ACTOR_SERVICE

namespace CYMO
{
	
	//ActorServiceWrapper
	class ActorServiceWrapper : public ActorServiceInterface
	{
	public:
		ActorServiceWrapper(AsynchronousMethodQueue *queue, ActorService *service) : ami(queue, service) {}

	private: //overriden from ActorServiceInterface			
		Actor *create_actor(QString name, bool master, QString model = "bob")
		{
			return ami.invoke(&ActorServiceInterface::create_actor, name, master, model);
		}

		Actor *create_actor(QString name, bool master, const QStringList mesh_names, const KeyValueList material_names, float elevation = 0.0f, float scale_factor = 1.0f)
		{
			return ami.invoke(&ActorServiceInterface::create_actor, name, master, mesh_names, material_names, elevation, scale_factor);
		}

		ActorMotion *create_motion(Actor *actor, QString name, ActorMotion *parent = NULL)
		{
			return ami.invoke(&ActorServiceInterface::create_motion, actor, name, parent);
		}
		
		void destroy_actor(QString name)
		{
			ami.invoke(&ActorServiceInterface::destroy_actor, name);
		}

		void destroy_motion(ActorMotion *animation)
		{
			ami.invoke(&ActorServiceInterface::destroy_motion, animation);
		}

		Actor *get_actor(QString name)
		{
			return ami.invoke(&ActorServiceInterface::get_actor, name);
		}

		int get_actor_count()
		{
			return ami.invoke(&ActorServiceInterface::get_actor_count);
		}

		Actor *get_main_actor()
		{
			return ami.invoke(&ActorServiceInterface::get_main_actor);
		}

		void set_ghost_mode(bool ghost_mode)
		{
			ami.invoke(&ActorServiceInterface::set_ghost_mode, ghost_mode);
		}

	private:
		AsynchronousMethodInvoker<ActorServiceInterface> ami;
	};

	//ActorItem
	class ActorItem : public ZoneHandler
	{
	public:
		ActorItem(ActorService *a_service, Actor *a_actor, bool main);
		virtual ~ActorItem();

	public: //overriden from ZoneHandler
		QString get_description();
		QString get_long_description();
		bool is_group_accessible(Ogre::Vector3 center);
		bool must_show_info() const { return _info_time >= 0; }

	public:
		void disable();
		void enable();
		void hide_info();
		void show_info();
		void update(float elapsed_time);

	public:
		ActorService *service;
		Actor *actor;
		TitleScreen *title_screen;
		Ogre::SceneNode *title_node;
		Ogre::Entity *title_entity;
		Ogre::Entity *ring_entity;
		Ogre::SceneNode *ring_node;
		bool main;
		bool enabled;
		float _info_time;
	};

	enum GroupItemIconType
	{
		IT_JOIN,
		IT_QUIT,
		IT_COUNT
	};

	//GroupItem
	class GroupItem : public IconListener
	{
	public:
		GroupItem(ActorService *service, NetGroupID group_id);
		virtual ~GroupItem();

	public:
		int get_actor_count() { return _actor_items.size(); }
		void add_actor_item(ActorItem *actor_item);		
		NetGroupID group_id() { return _group_id; }
		bool is_main() { return _main_group; }
		void reset();		
		void update(float elapsed_time);
		Ogre::Vector3 group_center() { return _last_group_center; }

	private: //overriden from IconListener
		void on_click(Icon *icon);

	private:
		void _check_group_object();
		void _show_icon(GroupItemIconType icon_type, const Ogre::Vector3 &position);
		void _hide_all();
		void _hide_icon(GroupItemIconType icon_type);		

	private:
		ActorService *_service;
		NetGroupID _group_id;
		TopIcon *_icons[IT_COUNT];
		Ogre::ManualObject *_group_object;
		QVector<ActorItem *> _actor_items;
		Ogre::Vector3 _last_group_center;
		bool _main_group;
		bool _visible;
	};

}

using namespace CYMO;

//ActorItem

ActorItem::ActorItem(ActorService *a_service, Actor *a_actor, bool a_main) :
service(a_service),
actor(a_actor),
main(a_main),
enabled(true)
{
	World::instance()->replica()->add_replica(actor);
	Ogre::Vector3 actor_size = actor->get_world_box().getSize();	
	//new title
	Ogre::MeshManager::getSingleton().createPlane("title_mesh_" + actor->name().toStdString(),
		Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, Ogre::Plane(Ogre::Vector3::NEGATIVE_UNIT_Z, 0), 1.0f, 0.25f);
	title_entity = World::instance()->_get_scene_manager()->createEntity("title_mesh_" + actor->name().toStdString());
	title_node = actor->get_base_node()->createChildSceneNode(Ogre::Vector3(0, actor_size.y + 0.2f, 0));
	title_node->attachObject(title_entity);			
	title_screen = World::instance()->screen_service()->create_title_screen("title_screen_" + actor->name(), QString::fromStdString(title_entity->getName()), QSize(128, 36));
	title_screen->set_title(actor->name());
	title_screen->set_property("player_name", actor->name());
	ring_entity = World::instance()->_get_scene_manager()->createEntity("prefab_torus.mesh");
	ring_entity->setMaterialName("ring_join_group");
	ring_entity->setVisible(false);
	ring_node = actor->get_base_node()->createChildSceneNode(Ogre::Vector3(0, CYMO_ACTOR_SERVICE_ICON_HEIGHT, 0));
	ring_node->attachObject(ring_entity);
	ring_node->scale(0.5, 0.5, 0.5);
	const QString zone_name = "zone_" + actor->name();
	QStringList entity_list = actor->get_entities();
	for (int i = 0; i < entity_list.size(); i++)
		ZoneManager::instance()->add_entity(zone_name, World::instance()->_get_scene_manager()->getEntity(entity_list[i].toStdString()));
	ZoneManager::instance()->get_zone_by_name(zone_name)->set_handler(this);
	hide_info();
}

ActorItem::~ActorItem()
{
	for (int i = 0; i < actor->get_motion_count(); i++) {
		ActorMotion *motion = actor->get_motion_by_index(i);
		if (motion)
			service->destroy_motion(motion);
	}
	title_node->detachAllObjects();
	World::instance()->_get_scene_manager()->destroySceneNode(title_node);
	World::instance()->_get_scene_manager()->destroyEntity(title_entity);
	World::instance()->screen_service()->destroy_screen("title_screen_" + actor->name());			
	World::instance()->_get_scene_manager()->destroySceneNode(ring_node);
	World::instance()->_get_scene_manager()->destroyEntity(ring_entity);
	World::instance()->replica()->remove_replica(actor);
}

void ActorItem::enable()
{
	enabled = true;
}

void ActorItem::disable()
{
	enabled = false;
	actor->hide();	
	title_screen->hide();
	ring_entity->setVisible(false);
	_info_time = -1;
}

QString ActorItem::get_description()
{
	if (enabled)
		show_info();
	return "#NO_TITLE";
}

QString ActorItem::get_long_description()
{
	if (enabled)
		show_info();
	return "#NO_TITLE";
}

void ActorItem::hide_info()
{
	title_screen->hide();
	_info_time = -1;
}

void ActorItem::show_info()
{
	_info_time = 0;
	if (!main) {
		title_screen->show();	
		if (service->_main_actor)
			service->_main_actor->show_info();
	}
}

void ActorItem::update(float elapsed_time)
{
	if (_info_time >= 0) {
		_info_time += elapsed_time;
		if (_info_time >= CYMO_ACTOR_SERVICE_SHOW_INFO_DURATION)
			hide_info();
	}
}

bool ActorItem::is_group_accessible(Ogre::Vector3 center)
{
	const Ogre::Vector3 actor_position = actor->get_position();
	const float distance = (center - actor_position).length();
	if (distance > CYMO_ACTOR_SERVICE_MAXIMUM_GROUP_DISTANCE) //check distance
		return false;
	Navigation *eye_navigation = World::instance()->ground_service()->get_navigation_by_point("eye", actor_position);
	return !eye_navigation || eye_navigation->get_hit_point(actor_position, center, NULL) == 1.0f; //check visibility
}

//GroupItem

GroupItem::GroupItem(ActorService *service, NetGroupID group_id) :
_service(service),
_group_id(group_id),
_group_object(NULL),
_main_group(false),
_last_group_center(Ogre::Vector3::ZERO),
_visible(false)
{
	for (int i = 0; i < IT_COUNT; i++)
		_icons[i] = NULL;
}

GroupItem::~GroupItem()
{
	for (int i = 0; i < IT_COUNT; i++) {
		TopIcon *icon = _icons[i];
		Ogre::SceneNode *attach_node = icon->get_attached_node();
		IconManager::instance()->destroy_icon(icon->icon_name());
		World::instance()->_get_scene_manager()->destroySceneNode(attach_node);		
	}
	if (_group_object) {
		World::instance()->_get_scene_manager()->destroySceneNode(_group_object->getParentSceneNode());
		delete _group_object;
	}
}

void GroupItem::_show_icon(GroupItemIconType icon_type, const Ogre::Vector3 &position)
{
	if (!_icons[icon_type]) { //create icon
		const QString suffix = "_actor_group_" + qNum(_group_id) + "_type_" + qNum(icon_type);
		Ogre::SceneNode *icon_node = NodeTemplateManager::instance()->apply_template("icon_join_group", suffix);
		if (icon_node) {
			QString icon_name, animation_name, icon_title;
			switch(icon_type) 
			{
			case IT_JOIN:
				icon_name = "icon_quit_group";
				animation_name = "anim_quit_group";
				icon_title = "Rejoindre le groupe";
				break;
			case IT_QUIT:
				icon_name = "icon_join_group";
				animation_name = "anim_join_group";
				icon_title = "Quitter le groupe";
				break;
			}
			_icons[icon_type] = static_cast<TopIcon *>(IconManager::instance()->create_icon(icon_name + suffix, "top", false, icon_node));
			if (_icons[icon_type]) {
				Ogre::SceneNode *attach_node = World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();
				_icons[icon_type]->attach_to(attach_node);
				_icons[icon_type]->set_animation(animation_name);
				_icons[icon_type]->set_height(CYMO_ACTOR_SERVICE_ICON_SIZE);
				_icons[icon_type]->set_max_scale(CYMO_ACTOR_SERVICE_ICON_MAX_SCALE);
				_icons[icon_type]->set_title(icon_title, Ogre::Vector3::ZERO, 0.5f, true);
			}
			else
				NodeTemplateManager::instance()->destroy_node(icon_node);
		}
		_icons[icon_type]->add_listener(this);
	}
	if (_icons[icon_type]) {
		_icons[icon_type]->get_attached_node()->setPosition(position);
		_icons[icon_type]->show();
	}
}

void GroupItem::_hide_icon(GroupItemIconType icon_type)
{
	if (_icons[icon_type]) {
		_icons[icon_type]->hide();
		_icons[icon_type]->set_state(0);
	}
}

void GroupItem::_check_group_object()
{
	if (!_group_object) {
		_group_object = new Ogre::ManualObject(QString("actor_group_object_" + qNum(_group_id)).toStdString());
		World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode()->attachObject(_group_object);
	}
}

void GroupItem::add_actor_item(ActorItem *actor_item)
{
	_actor_items.append(actor_item);	
	if (actor_item->main)
		_main_group = true;
}

void GroupItem::update(float elapsed_time)
{
	if (!_actor_items.isEmpty()) {
		bool must_show = _main_group;
		if (!_main_group) {
			for (int i = 0; i < _actor_items.size(); i++) { //check visibiliy
				if (_actor_items[i]->must_show_info()) {
					must_show = true;
					break;
				}
			}
		}
		//update group even if the group is not visible in order to get a smoothed group center position
		Ogre::Vector3 group_center = Ogre::Vector3::ZERO;			
		if (_actor_items.size() > 1) {
			Ogre::Vector3 actor_center(Ogre::Vector3::ZERO);
			for (int i = 0; i < _actor_items.size(); i++)
				actor_center += _actor_items[i]->actor->get_position();
			actor_center /= _actor_items.size();
			for (int i = 0; i < _actor_items.size(); i++) {
				Ogre::Vector3 group_dir = actor_center - _actor_items[i]->actor->get_position();
				group_dir.normalise();
				group_center += _actor_items[i]->actor->get_position() + group_dir * CYMO_ACTOR_SERVICE_ICON_DISTANCE;		
			}
			group_center /= _actor_items.size();
		}
		else
			group_center = _actor_items[0]->actor->get_position() + _actor_items[0]->actor->get_direction() * CYMO_ACTOR_SERVICE_ICON_DISTANCE;		
		if (_last_group_center == Ogre::Vector3::ZERO || (_last_group_center - group_center).length() > 5.0f)
			_last_group_center = group_center;
		else
			_last_group_center = 0.8f * _last_group_center + 0.2f * group_center;
		if (must_show) { //show
			_visible = true;
			if (_main_group) {
				if (_actor_items.size() > 1) {
					_show_icon(IT_QUIT, _last_group_center + Ogre::Vector3::UNIT_Y * CYMO_ACTOR_SERVICE_ICON_HEIGHT);
					_icons[IT_QUIT]->set_state(3);
					_icons[IT_QUIT]->update(elapsed_time);
					for (int i = 0; i < _actor_items.size(); i++) {
						_actor_items[i]->ring_entity->setVisible(true);
						_actor_items[i]->ring_entity->setMaterialName("ring_quit_group");
					}
				}
			}
			else if (_service->_main_group_item && _service->_main_group_item->get_actor_count() <= 1) {
				_show_icon(IT_JOIN, _last_group_center + Ogre::Vector3::UNIT_Y * CYMO_ACTOR_SERVICE_ICON_HEIGHT);
				_icons[IT_JOIN]->update(elapsed_time);
				if (_actor_items.size() > 1) {
					_icons[IT_JOIN]->set_state(2);
					for (int i = 0; i < _actor_items.size(); i++) {
						_actor_items[i]->ring_entity->setVisible(true);
						_actor_items[i]->ring_entity->setMaterialName("ring_join_group");
					}
				}
			}
			if (_actor_items.size() > 1) {
				_check_group_object();
				_group_object->clear();
				const Ogre::Vector3 camera_position = World::instance()->_get_camera()->getRealPosition();
				const Ogre::Vector3 camera_direction = World::instance()->_get_camera()->getRealDirection();
				for (int i = 0; i < _actor_items.size(); i++) {
					ActorItem *item = _actor_items[i];
					if (item) {
						Ogre::Vector3 actor_dir = item->actor->get_position() - _last_group_center;
						float actor_dir_len = actor_dir.normalise();
						if (actor_dir_len > 1.0f) {
							const Ogre::Vector3 p1 = _last_group_center + Ogre::Vector3::UNIT_Y * CYMO_ACTOR_SERVICE_ICON_HEIGHT + actor_dir * 0.5f;
							const Ogre::Vector3 p2 = _last_group_center + Ogre::Vector3::UNIT_Y * CYMO_ACTOR_SERVICE_ICON_HEIGHT + actor_dir * (actor_dir_len - 0.5f);						
							Ogre::Vector3 dir_line = p2 - p1;
							dir_line.normalise();
							Ogre::Vector3 middle = (p1 + p2) * 0.5f;
							Ogre::Vector3 dir_camera = camera_position - middle;
							dir_camera.normalise();
							Ogre::Vector3 up = dir_camera.crossProduct(dir_line);
							Ogre::Vector3 right = dir_line.crossProduct(up);
							OgreDraw::draw_line(_group_object, p1, p2, CYMO_ACTOR_SERVICE_LINE_WIDTH, right, _main_group ? "line_quit_group" : "line_join_group");
						}
					}
				}
				_group_object->setVisible(true);
			}		
		}
		else //hide
			_hide_all();
	}
}

void GroupItem::_hide_all()
{
	if (_visible) {
		for (int i = 0; i < IT_COUNT; i++) 
			_hide_icon((GroupItemIconType)i);
		if (_group_object) {
			_group_object->clear();	
			_group_object->setVisible(false);
		}
		for (int i = 0; i < _actor_items.size(); i++)
			_actor_items[i]->ring_entity->setVisible(false);
		_visible = false;
	}
}

void GroupItem::reset()
{
	_hide_all();
	_actor_items.clear();
	_main_group = false;
}

void GroupItem::on_click(Icon *icon)
{
	for (int i = 0; i < _actor_items.size(); i++)
		_actor_items[i]->show_info();
	if (_main_group)		
		_service->_quit_group(_group_id);
	else if (_service->_main_actor) {
		if (_service->_main_actor->is_group_accessible(_last_group_center))
			_service->_join_group(_group_id);
		else
			World::instance()->show_message("Veuillez d'abord voud rapprocher du groupe", WMT_PLAYER);
	}
}

//ActorService

ActorService::ActorService(const QString &name) : Service(name),
#ifdef DEBUG_CYMO_ACTOR_SERVICE
_trace_time(0)
#endif
_initialised(false),
_started(false),
_actor_factory(new ActorFactory),
_main_actor(NULL),
_main_peer_id(-1),
_group_updated(false),
_main_group_item(NULL),
_check_distance_time(0)
{
	_wrapper = new ActorServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

ActorService::~ActorService()
{
	_clear();	
	delete _wrapper;
	delete _actor_factory;
}

QStringList ActorService::accepted_events()
{
	QStringList accepted_events;
	accepted_events.append("new_player");
	accepted_events.append("delete_player");
	accepted_events.append("join_group");
	accepted_events.append("quit_group");
	accepted_events.append("group_update");
	return accepted_events;
}

void ActorService::event(Event *event)
{
	if (!_started)
		return;
	if (event->type() == EventManager::instance()->get_type("new_player")) {
		const QString &player_name = event->params().value("name");
		if (player_name != "") {
			const bool is_master = World::instance()->net()->player_name() == player_name;
			const int bob_id = 1 + (World::instance()->net()->player_id(player_name) % 2);
			if (bob_id >= 1) {
				QString bob_model = "bob" + qNum(bob_id);
				Actor *actor = create_actor(player_name, is_master, bob_model);
				if (!actor)
					return;
				World *world = World::instance();
				Ogre::Vector3 ground_pos;
				if (world->_get_scene_manager()->hasSceneNode("ground"))
					ground_pos = world->_get_scene_manager()->getSceneNode("ground")->_getDerivedPosition();
				else
					ground_pos = world->ground_service()->clamp_to_ground(Ogre::Vector3(0, 0, 0));
				Ogre::Vector3 actor_pos;
				for (int i = 0; i < 10; i++) {
					actor_pos.x = ground_pos.x - 70.0f + rand() * 40.0f / RAND_MAX;
					actor_pos.z = ground_pos.z - 20.0f + rand() * 40.0f / RAND_MAX;
					actor_pos = world->ground_service()->clamp_to_ground(actor_pos);
					if (actor_pos.y > ground_pos.y - 1.0f) {
						actor->set_position(actor_pos);
						break;
					}
				}
				actor->show();
			}
		}
	}
	else if (event->type() == EventManager::instance()->get_type("delete_player")) {
		const QString &player_name = event->params().value("name");
		ActorItem *item = _actors.value(player_name, NULL);
		if (item)
			item->disable();
	}
	else if (
		event->type() == EventManager::instance()->get_type("join_group") ||
		event->type() == EventManager::instance()->get_type("quit_group") ||
		event->type() == EventManager::instance()->get_type("group_update"))
		_group_updated = true;
}

void ActorService::get_statistics(KeyValueList &stats)
{
	//TODO
}

bool ActorService::initialise(const KeyValueList &params)
{
	if (_started)
		return false;	
	_initialised = true;
	return _initialised;
}

bool ActorService::is_started() const
{
	return _started;
}

ActorServiceInterface *ActorService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void ActorService::start()
{
	if (!_initialised || _started)
		return;	
	_started = true;

}

void ActorService::stop()
{
	if (!_started)
		return;	
	_started = false;
}

void ActorService::update(float elapsed_time)
{
	if (_group_updated) { //synchronise groups
		_main_group_item = NULL;
		//hide all
		for (QHash<NetGroupID, GroupItem *>::iterator it = _group_items.begin(); it != _group_items.end(); ++it)
			(*it)->reset();
		//show needed
		NetServiceInterface *net = World::instance()->net();	
		GroupServiceInterface *group_service = World::instance()->group_service();	
		QVector<NetGroupID> group_ids = group_service->get_active_groups(_main_group_type);		
		for (int i = 0; i < group_ids.size(); i++) {
			NetGroup *group = group_service->get_group(group_ids[i]);			
			GroupItem *group_item = _group_items.value(group->group_id());
			if (!group_item) {
				group_item = new GroupItem(this, group->group_id());
				_group_items.insert(group->group_id(), group_item);
			}
			NetGroup::Iterator it = group->get_peer_iterator();
			while (it.has_next()) {
				ActorItem *actor_item = _actors.value(net->player_name(group->get_next_peer(it)));
				if (actor_item && actor_item->enabled)
					group_item->add_actor_item(actor_item);
			}
			if (group_item->is_main())
				_main_group_item = group_item;
		}
		_group_updated = false;
	}
	for (QHash<QString, ActorItem *>::iterator it = _actors.begin(); it != _actors.end(); ++it) { //update actors
		ActorItem *item = it.value();
		if (item->enabled) {
			item->update(elapsed_time);
			item->actor->update(elapsed_time);
		}
	}
	for (QHash<NetGroupID, GroupItem *>::iterator it = _group_items.begin(); it != _group_items.end(); ++it) { //update groups
		GroupItem *group_item = it.value();
		group_item->update(elapsed_time);
	}
	_check_distance_time += elapsed_time;
	if (_check_distance_time >= 0.25f) { //check distance
		_check_distance_time = 0.0f;
		if (_main_group_item && !_main_actor->is_group_accessible(_main_group_item->group_center()))
			_quit_group(_main_group_item->group_id());
	}
#ifdef DEBUG_CYMO_ACTOR_SERVICE
	_trace_time += elapsed_time;
	if (_actor_factory && _trace_time > 0.05f) {
		_trace_time = 0.0f;
		QVector<QPair<QString, float> > weights;
		_actor_factory->get_weights(weights);
		for (int i = 0; i < weights.size(); i++) {
			FILE *f = _trace_files.value(weights[i].first, NULL);
			if (!f) {
				QString file_name = "motion_" + weights[i].first + ".log";
				file_name = file_name.replace("/", "-");
				f = fopen(file_name.toAscii().data(), "wt");
				_trace_files.insert(weights[i].first, f);
			}
			fprintf(f, "%d %g\n", sys->elapsed_time(), weights[i].second);
			fflush(f);
		}
	}
#endif
}

void ActorService::_clear()
{
	stop();
	//need to clear
}	

void ActorService::_add_actor(QString name, bool master, Actor *actor)
{	
	bool main = false;
	if (!_main_actor && master) {
		main = true;
		_main_peer_id = World::instance()->net()->player_id(name);		
		_main_group_type = World::instance()->net()->get_group_type("main");
		GroupServiceInterface *group_service = World::instance()->group_service();
		if (group_service)
			group_service->subscribe(_main_group_type);		
	}
	ActorItem *item = new ActorItem(this, actor, main);
	if (main)
		_main_actor = item;
	_items.append(item);
	_actors.insert(name, item);	
}

Actor *ActorService::create_actor(QString name, bool master, QString model)
{
	if (_actors.contains(name)) {
		qWarning() << "[ActorService::create_actor] actor " + name + " is already created";
		return NULL;
	}
	Actor *actor = _actor_factory->create_actor(name, master, model);
	if (actor)
		_add_actor(name, master, actor);
	return actor;
}

Actor *ActorService::create_actor(QString name, bool master, const QStringList mesh_names, const KeyValueList material_names, float elevation, float scale_factor)
{
	if (_actors.contains(name)) {
		qWarning() << "[ActorService::create_actor] actor " + name + " is already created";
		return NULL;
	}
	Actor *actor = _actor_factory->create_actor(name, master, mesh_names, material_names, elevation, scale_factor);
	if (actor)
		_add_actor(name, master, actor);
	return actor;
}

void ActorService::destroy_actor(QString name)
{
	ActorItem *actor_item = _actors.value(name, NULL);
	if (actor_item) {
		const int index = _items.indexOf(actor_item);
		if (index >= 0)
			_items.remove(index);
		_actors.remove(name);
		_actor_factory->destroy_actor(actor_item->actor);
		delete actor_item;
	}
}

ActorMotion *ActorService::create_motion(Actor *actor, QString name, ActorMotion *parent)
{
	return _actor_factory->create_motion(actor, name, parent);
}

Actor *ActorService::get_actor(QString name)
{
	ActorItem *actor_item = _actors.value(name, NULL);
	if (actor_item)
		return actor_item->actor;
	return NULL;
}

void ActorService::destroy_motion(ActorMotion *motion)
{
	_actor_factory->destroy_motion(motion);
}

int ActorService::get_actor_count()
{
	return _actors.size();
}

Actor *ActorService::get_main_actor()
{
	if (_main_actor)
		return _main_actor->actor;
	return NULL;
}

void ActorService::_join_group(NetGroupID group_id)
{
	GroupServiceInterface *group_service = World::instance()->group_service();	
	group_service->join_group(group_id);
}

void ActorService::_quit_group(NetGroupID group_id)
{
	GroupServiceInterface *group_service = World::instance()->group_service();	
	group_service->quit_group(group_id);
}	

void ActorService::set_ghost_mode(bool ghost_mode)
{
	for (int i = 0; i < _items.size(); i++)
		_items[i]->actor->set_ghost_mode(ghost_mode);
}