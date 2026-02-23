//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_reactor_service.h"

#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_reactor.h"
#include "cymo_reactor_factory.h"
#include "cymo_world.h"

#include <QStringList>
#include <QtDebug>

namespace CYMO
{
	
	//ReactorServiceWrapper
	class ReactorServiceWrapper : public ReactorServiceInterface
	{
	public:
		ReactorServiceWrapper(AsynchronousMethodQueue *queue, ReactorService *service) : ami(queue, service) {}

	private: //overriden from ReactorServiceInterface	
		virtual Reactor *create_reactor(Ogre::Entity *entity, QString type)
		{
			return ami.invoke(&ReactorServiceInterface::create_reactor, entity, type);
		}
		
		virtual void destroy_reactor(Ogre::Entity *entity)
		{
			return ami.invoke(&ReactorServiceInterface::destroy_reactor, entity);
		}

	private:
		AsynchronousMethodInvoker<ReactorServiceInterface> ami;
	};

}

using namespace CYMO;

//ReactorService

ReactorService::ReactorService(const QString &name) : Service(name),
_initialised(false),
_started(false),
_reactor_factory(new ReactorFactory)
{
	_wrapper = new ReactorServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

ReactorService::~ReactorService()
{
	_clear();
	delete _wrapper;
	delete _reactor_factory;
}

QStringList ReactorService::accepted_events()
{
	return QStringList();
}

void ReactorService::event(Event *event)
{
	return;
}

void ReactorService::get_statistics(KeyValueList &stats)
{
	//TODO
}

bool ReactorService::initialise(const KeyValueList &params)
{
	if (_started)
		return false;	
	_initialised = true;
	return _initialised;
}

bool ReactorService::is_started() const
{
	return _started;
}

ReactorServiceInterface *ReactorService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void ReactorService::start()
{
	if (!_initialised || _started)
		return;	
	_started = true;
}

void ReactorService::stop()
{
	if (!_started)
		return;	
	_started = false;
}

void ReactorService::update(float elapsed_time)
{
	if (!_started)
		return;	
}

void ReactorService::_clear()
{
	stop();
}	

Reactor *ReactorService::create_reactor(Ogre::Entity *entity, QString type)
{
	if (_reactors.contains(entity)) {
		qWarning() << "[ReactorService::create_reactor] a reactor is already created with entity " + QString::fromStdString(entity->getName());
		return NULL;
	}
	Reactor *reactor = _reactor_factory->create_reactor(entity, type);
	if (!reactor) {
		qWarning() << "[ReactorService::create_reactor] unable to create reactor entity " + QString::fromStdString(entity->getName());
		return NULL;
	}
	_reactors.insert(entity, reactor);
	return reactor;
}

void ReactorService::destroy_reactor(Ogre::Entity *entity)
{
	Reactor *reactor = _reactors.value(entity, NULL);
	if (reactor) {
		_reactors.remove(entity);
		_reactor_factory->destroy_reactor(reactor);
	}
}