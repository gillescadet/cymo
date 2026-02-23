//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_door_service.h"

#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_door.h"
#include "cymo_replica_service_interface.h"
#include "cymo_world.h"

#include <QStringList>
#include <QtDebug>

namespace CYMO
{
	
	//DoorServiceWrapper
	class DoorServiceWrapper : public DoorServiceInterface
	{
	public:
		DoorServiceWrapper(AsynchronousMethodQueue *queue, DoorService *service) : ami(queue, service) {}

	private: //overriden from DoorServiceInterface	
		virtual Door *create_door(Ogre::Entity *entity, QString animation, float opening_distance, float closing_time)
		{
			return ami.invoke(&DoorServiceInterface::create_door, entity, animation, opening_distance, closing_time);
		}
		
		virtual void destroy_door(Ogre::Entity *entity)
		{
			return ami.invoke(&DoorServiceInterface::destroy_door, entity);
		}
		
		virtual void set_head_position(Ogre::Vector3 position)
		{
			return ami.invoke(&DoorServiceInterface::set_head_position, position);
		}

	private:
		AsynchronousMethodInvoker<DoorServiceInterface> ami;
	};

}

using namespace CYMO;

//DoorService

DoorService::DoorService(const QString &name) : Service(name),
_initialised(false),
_started(false),
_position_defined(false),
_replica_service_interface(NULL)
{
	_wrapper = new DoorServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

DoorService::~DoorService()
{
	_clear();
	delete _wrapper;
}

QStringList DoorService::accepted_events()
{
	return QStringList();
}

void DoorService::event(Event *event)
{
	return;
}

void DoorService::get_statistics(KeyValueList &stats)
{
	//TODO
}

bool DoorService::initialise(const KeyValueList &params)
{
	if (_started)
		return false;	
	_initialised = true;
	return _initialised;
}

bool DoorService::is_started() const
{
	return _started;
}

DoorServiceInterface *DoorService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void DoorService::start()
{
	if (!_initialised || _started)
		return;	
	_started = true;
}

void DoorService::stop()
{
	if (!_started)
		return;	
	_started = false;
}

void DoorService::update(float elapsed_time)
{
	if (!_replica_service_interface) {
		_replica_service_interface = World::instance()->replica();
		if (_replica_service_interface)
			for (QHash<Ogre::Entity *, Door *>::iterator it = _doors.begin(); it != _doors.end(); ++it)
				_replica_service_interface->add_replica(it.value());
	}
	if (!_position_defined)
		return;	
	for (QHash<Ogre::Entity *, Door *>::iterator it = _doors.begin(); it != _doors.end(); ++it) {
		it.value()->set_head_position(_head_position);
		it.value()->update(elapsed_time);
	}
}

void DoorService::_clear()
{
	stop();
}	

Door *DoorService::create_door(Ogre::Entity *entity, QString animation, float opening_distance, float closing_time)
{
	if (_doors.contains(entity)) {
		qWarning() << "[DoorService::create_door] a door is already created with entity " + QString::fromStdString(entity->getName());
		return NULL;
	}
	Door *door = new Door(entity, animation, opening_distance, closing_time);
	_doors.insert(entity, door);
	return door;
}

void DoorService::destroy_door(Ogre::Entity *entity)
{
	Door *door = _doors.value(entity, NULL);
	if (door) {
		_doors.remove(entity);
		delete door;
	}
}

void DoorService::set_head_position(Ogre::Vector3 position)
{
	if (!_started)
		return;	
	_head_position = position;
	_position_defined = true;
}