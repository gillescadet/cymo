//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_ground_service.h"

#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_checkpoint.h"
#include "cymo_ground.h"
#include "cymo_ground_entity.h"
#include "cymo_navigation.h"
#include "cymo_navigation_entity.h"
#include "cymo_world.h"
#include "cymo_zone.h"
#include "cymo_zone_manager.h"

#include <QStringList>
#include <QtDebug>

namespace CYMO
{

	//GroundServiceWrapper
	class GroundServiceWrapper : public GroundServiceInterface
	{
	public:
		GroundServiceWrapper(AsynchronousMethodQueue *queue, GroundService *service) : ami(queue, service) {}

	private: //overriden from GroundServiceInterface
		Ground *add_ground(Ground *ground)
		{
			return ami.invoke(&GroundServiceInterface::add_ground, ground);
		}

		virtual Checkpoint *create_checkpoint(QString name, QString scene, QString zone, Ogre::Vector3 position, float radius)
		{
			return ami.invoke(&GroundServiceInterface::create_checkpoint, name, scene, zone, position, radius);
		}

		Ground *create_ground_entity(QString name, QString scene, Ogre::Entity *entity)
		{
			return ami.invoke(&GroundServiceInterface::create_ground_entity, name, scene, entity);
		}

		Navigation *create_navigation_entity(QString name, QString scene, Ogre::Entity *entity)
		{
			return ami.invoke(&GroundServiceInterface::create_navigation_entity, name, scene, entity);
		}

		Ogre::Vector3 clamp_to_ground(Ogre::Vector3 position)
		{
			return ami.invoke(&GroundServiceInterface::clamp_to_ground, position);
		}

		bool is_ground(Ogre::Entity *entity)
		{
			return ami.invoke(&GroundServiceInterface::is_ground, entity);
		}

		bool is_walkable_point(Ogre::Vector3 position)
		{
			return ami.invoke(&GroundServiceInterface::is_walkable_point, position);
		}

		Checkpoint *get_checkpoint_by_point(QString name, Ogre::Vector3 point)
		{
			return ami.invoke(&GroundServiceInterface::get_checkpoint_by_point, name, point);
		}
		
		Checkpoint *get_checkpoint_by_scene(QString name, QString scene)
		{
			return ami.invoke(&GroundServiceInterface::get_checkpoint_by_scene, name, scene);
		}

		Navigation *get_navigation_by_point(QString name, Ogre::Vector3 point)
		{
			return ami.invoke(&GroundServiceInterface::get_navigation_by_point, name, point);
		}

		Navigation *get_navigation_by_scene(QString name, QString scene)
		{
			return ami.invoke(&GroundServiceInterface::get_navigation_by_scene, name, scene);
		}		

		Zone *get_zone(Ogre::Vector3 point)
		{
			return ami.invoke(&GroundServiceInterface::get_zone, point);
		}

		void remove_ground(QString name)
		{
			return ami.invoke(&GroundServiceInterface::remove_ground, name);
		}

		void remove_navigation(QString name, QString scene)
		{
			return ami.invoke(&GroundServiceInterface::remove_navigation, name, scene);
		}

		void set_min_altitude(float min_altitude)
		{
			return ami.invoke(&GroundServiceInterface::set_min_altitude, min_altitude);
		}

	private:
		AsynchronousMethodInvoker<GroundServiceInterface> ami;
	};

}

using namespace CYMO;

//GroundService

GroundService::GroundService(const QString &name) : Service(name),
_initialised(false),
_started(false),
_position_defined(false),
_min_altitude(0.0f)
{
	_wrapper = new GroundServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

GroundService::~GroundService()
{
	_clear();
	delete _wrapper;
}

QStringList GroundService::accepted_events()
{
	return QStringList();
}

void GroundService::event(Event *event)
{
	return;
}

void GroundService::get_statistics(KeyValueList &stats)
{
	//TODO
}

bool GroundService::initialise(const KeyValueList &params)
{
	if (_started)
		return false;	
	_initialised = true;
	return _initialised;
}

bool GroundService::is_started() const
{
	return _started;
}

GroundServiceInterface *GroundService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void GroundService::start()
{
	if (!_initialised || _started)
		return;	
	_started = true;
}

void GroundService::stop()
{
	if (!_started)
		return;	
	_started = false;
}

void GroundService::update(float elapsed_time)
{
}

void GroundService::_clear()
{
	stop();
	for (QHash<QString, Ground *>::iterator it = _grounds.begin(); it != _grounds.end(); ++it) {
		Ground *ground = it.value();
		if (!ground->do_not_distroy())
			delete ground;
	}
	_grounds.clear();
	for (QHash<QString, Navigation *>::iterator it = _navigations.begin(); it != _navigations.end(); ++it) {
		Navigation *nav = it.value();
		delete nav;
	}
	_navigations.clear();
}	

Ground *GroundService::add_ground(Ground *ground)
{
	if (_grounds.contains(ground->name())) {
		qWarning() << "[GroundService::add_ground] a ground nammed " + ground->name() + " is already created";
		return NULL;
	}
	_grounds.insert(ground->name(), ground);
	return ground;
}

Ground *GroundService::create_ground_entity(QString name, QString scene, Ogre::Entity *entity)
{
	if (_grounds.contains(name)) {
		qWarning() << "[GroundService::create_ground_entity] a ground nammed " + name + " is already created";
		return NULL;
	}
	if (_entities.contains(entity)) {
		qWarning() << "[GroundService::create_ground_entity] an entity nammed " + QString::fromStdString(entity->getName()) + " is already in use";
		return NULL;
	}
	Ground* ground = new GroundEntity(name, scene, entity);
	_grounds.insert(ground->name(), ground);	
	_entities.insert(entity, ground);
	return ground;
}

Navigation *GroundService::create_navigation_entity(QString name, QString scene, Ogre::Entity *entity)
{
	const QString scene_name = scene + "." + name;
	if (_navigations.contains(scene_name)) {
		qWarning() << "[GroundService::create_navigation] a navigation nammed " + scene_name + " is already created";
		return NULL;
	}
	Navigation *nav = new NavigationEntity(name, scene, entity);
	_navigations.insert(scene_name, nav);
	return nav;
}

float GroundService::_nearest_scene(const Ogre::Vector3 &point, QString &scene)
{
	float max_height = -FLT_MAX;
	for (QHash<QString, Ground *>::iterator it = _grounds.begin(); it != _grounds.end(); ++it) {
		Ground *ground = it.value();
		if (ground->is_on_ground(point)) {
			const float height = ground->get_height(point);
			if (height > max_height) {
				max_height = height;
				scene = ground->scene();
			}
		}
	}
	return max_height;
}

Ogre::Vector3 GroundService::clamp_to_ground(Ogre::Vector3 point)
{
	QString nearest_scene;
	const float max_height = _nearest_scene(point, nearest_scene);
	if (max_height > -FLT_MAX) {
		Navigation *nav = get_navigation_by_scene("ground", nearest_scene);
		if (nav)
			point = nav->get_nearest_point(point);
		point.y = max_height;
	}
	return point;
}

void GroundService::remove_ground(QString name)
{
	Ground *ground = _grounds.value(name, NULL);
	if (ground) {
		_grounds.remove(name);
		if (!ground->do_not_distroy())
			delete ground;
	}
}

void GroundService::remove_navigation(QString name, QString scene)
{
	const QString scene_name = scene + "." + name;
	Navigation *nav = _navigations.value(name, NULL);
	if (nav) {
		_navigations.remove(name);
		delete nav;
	}
}

Checkpoint *GroundService::get_checkpoint_by_point(QString name, Ogre::Vector3 point)
{
	QString nearest_scene;
	const float max_height = _nearest_scene(point, nearest_scene);
	if (max_height > -FLT_MAX)
		return get_checkpoint_by_scene(name, nearest_scene);
	return NULL;
}

Checkpoint *GroundService::get_checkpoint_by_scene(QString name, QString scene)
{
	return _checkpoints.value(scene + "." + name, NULL);
}

Navigation *GroundService::get_navigation_by_point(QString name, Ogre::Vector3 point)
{
	QString nearest_scene;
	const float max_height = _nearest_scene(point, nearest_scene);
	if (max_height > -FLT_MAX)
		return get_navigation_by_scene(name, nearest_scene);
	return NULL;
}

Navigation *GroundService::get_navigation_by_scene(QString name, QString scene)
{
	return _navigations.value(scene + "." + name, NULL);
}

Zone *GroundService::get_zone(Ogre::Vector3 point)
{
	QString nearest_scene;
	const float max_height = _nearest_scene(point, nearest_scene);
	if (max_height > -FLT_MAX) {
		Navigation *nav = get_navigation_by_scene("ground", nearest_scene);
		if (nav)
			return ZoneManager::instance()->get_zone_by_name(nav->get_zone_name(point));
	}
	return NULL;
}

bool GroundService::is_ground(Ogre::Entity *entity)
{
	return _entities.contains(entity);
}

bool GroundService::is_walkable_point(Ogre::Vector3 position)
{
	return position.y > _min_altitude + 0.05f;
}

void GroundService::set_min_altitude(float min_altitude)
{
	_min_altitude = min_altitude;
}

Checkpoint *GroundService::create_checkpoint(QString name, QString scene, QString zone, Ogre::Vector3 position, float radius)
{
	const QString scene_name = scene + "." + name;
	if (_checkpoints.contains(scene_name)) {
		qWarning() << "[GroundService::create_checkpoint] a check point nammed " + scene_name + " is already created";
		return NULL;
	}
	Checkpoint *checkpoint = new Checkpoint(name, scene, zone, position, radius);
	_checkpoints.insert(scene_name, checkpoint);
	return checkpoint;
}