//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
#include "OgreEntity.h"
//OGRE_END

#include "cymo_robot_service.h"

#include "cymo_archive_manager.h"
#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_robot.h"
#include "cymo_world.h"

#include <QStringList>
#include <QtDebug>

namespace CYMO
{

	//RobotServiceWrapper
	class RobotServiceWrapper : public RobotServiceInterface
	{
	public:
		RobotServiceWrapper(AsynchronousMethodQueue *queue, RobotService *service) : ami(queue, service) {}

	private: //overriden from RobotServiceInterface	
		Robot *create_robot(Ogre::Entity *entity)
		{
			return ami.invoke(&RobotServiceInterface::create_robot, entity);
		}
		
		void destroy_robot(Ogre::Entity *entity)
		{
			ami.invoke(&RobotServiceInterface::destroy_robot, entity);
		}
		
		Robot *get_robot(Ogre::Entity *entity)
		{
			return ami.invoke(&RobotServiceInterface::get_robot, entity);
		}
		
		int get_robot_count()
		{
			return ami.invoke(&RobotServiceInterface::get_robot_count);
		}

	private:
		AsynchronousMethodInvoker<RobotServiceInterface> ami;
	};

}

using namespace CYMO;

//RobotService

RobotService::RobotService(const QString &name) : Service(name),
_initialised(false),
_started(false)
{
	_wrapper = new RobotServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

RobotService::~RobotService()
{
	_clear();
	delete _wrapper;
}

QStringList RobotService::accepted_events()
{
	return QStringList();
}

void RobotService::event(Event *event)
{
	return;
}

void RobotService::get_statistics(KeyValueList &stats)
{
	//TODO
}

bool RobotService::initialise(const KeyValueList &params)
{
	if (_started)
		return false;	
	_initialised = true;
	return _initialised;
}

bool RobotService::is_started() const
{
	return _started;
}

RobotServiceInterface *RobotService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void RobotService::start()
{
	if (!_initialised || _started)
		return;	
	_started = true;
}

void RobotService::stop()
{
	if (!_initialised || !_started)
		return;	
	for (QHash<Ogre::Entity *, Robot *>::iterator it = _robots.begin(); it != _robots.end(); it++)
		it.value()->activate(false);
	_started = false;
}

void RobotService::update(float elapsed_time)
{
	if (!_started)
		return;
	for (QHash<Ogre::Entity *, Robot *>::iterator it = _robots.begin(); it != _robots.end(); it++) {
		Robot *robot = it.value();			
		if (!robot->is_active())
			robot->activate(true);
		robot->_update(elapsed_time);
	}		
}

void RobotService::_clear()
{
	stop();
	for (QHash<Ogre::Entity *, Robot *>::iterator it = _robots.begin(); it != _robots.end(); it++)
		delete it.value();
	_robots.clear();
}	

Robot *RobotService::create_robot(Ogre::Entity *entity)
{
	if (_robots.contains(entity)) {
		qWarning() << "[RobotService::create_robot] robot " + QString::fromStdString(entity->getName()) + " is already defined";
		return NULL;
	}
	Robot *robot = new Robot(entity);
	_robots.insert(entity, robot);
	return robot;
}

void RobotService::destroy_robot(Ogre::Entity *entity)
{
	Robot *robot = _robots.value(entity, NULL);
	if (robot) {
		_robots.remove(entity);
		delete robot;
	}
}

Robot *RobotService::get_robot(Ogre::Entity *entity)
{
	return _robots.value(entity);
}

int RobotService::get_robot_count()
{
	return _robots.size();
}