//Gilles Cadet (November 2009)

#include "cymo_replica_service.h"

#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_net_client_replica.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_replica.h"

#include <QtDebug>
#include <QUrl>

#define REPLICA_SERVICE_MIN_DISPATCH_TIME	0.10f //10 Hz
//#define REPLICA_SERVICE_MIN_DISPATCH_TIME	0.05f //20 Hz

using namespace CYMO;

namespace CYMO
{

	//ReplicaServiceWrapper
	class ReplicaServiceWrapper : public ReplicaServiceInterface
	{
	public:
		ReplicaServiceWrapper(AsynchronousMethodQueue *queue, ReplicaService *service) : ami(queue, service) {}

	public:
		bool add_replica(Replica *replica)
		{
			return ami.invoke(&ReplicaServiceInterface::add_replica, replica);
		}
		void remove_all()
		{
			ami.invoke(&ReplicaServiceInterface::remove_all);
		}
		void remove_replica(Replica *replica)
		{
			ami.invoke(&ReplicaServiceInterface::remove_replica, replica);
		}

	private:
		AsynchronousMethodInvoker<ReplicaServiceInterface> ami;
	};

}

//ReplicaService

ReplicaService::ReplicaService(const QString &name) : Service(name),
_initialised(false),
_started(false),
_send_count(0),
_elapsed_time(0.0f)
{
	_wrapper = new ReplicaServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

ReplicaService::~ReplicaService()
{
	_clear();
	delete _wrapper;
}

QStringList ReplicaService::accepted_events()
{
	return QStringList();
}

void ReplicaService::event(Event *game_event)
{
	//nothing to todo
}

void ReplicaService::get_statistics(KeyValueList &stats)
{
	stats.insert("send_count", qNum(_send_count));
}

bool ReplicaService::initialise(const KeyValueList &params)
{
	_initialised = true;
	return true;
}

bool ReplicaService::is_started() const
{
	return _started;
}

ReplicaServiceInterface *ReplicaService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void ReplicaService::start()
{
	_started = _initialised;
}

void ReplicaService::stop()
{
	_started = false;
}

void ReplicaService::update(float elapsed_time)
{
	if (!_started)
		return;
	_elapsed_time += elapsed_time;
	if (_elapsed_time > REPLICA_SERVICE_MIN_DISPATCH_TIME) {
		for (int i = 0; i < _replicas.size(); i++) {
			Replica *r = _replicas[i].first;		
			if (r->is_master() && r->updated()) {
				NetClientReplica *nr = static_cast<NetClientReplica *>(_replicas[i].second->object());
				nr->dispatch(r);
			}
		}
		_elapsed_time = 0.0f;
	}
}

void ReplicaService::_clear()
{
	for (int i = 0; i < _replicas.size(); i++)
		NetClientHandleFactory::instance()->destroy_handle(_replicas[i].second);
}

bool ReplicaService::add_replica(Replica *replica)
{
	QUrl url("cymo://master");
	QString path = replica->name();
	url.setPath(path.replace('#', "NUM"));
	url.addQueryItem("class", "NetReplica");
	NetHandle *nh = NetClientHandleFactory::instance()->create_handle(url.toString());
	if (!nh) {
		qWarning() << "[ReplicaService::add_replica] unable to create NetClientReplica handle";
		return false;
	}
	NetClientReplica *net_client_replica = static_cast<NetClientReplica *>(nh->object());
	if (!net_client_replica) {
		qWarning() << "[ReplicaService::add_replica] unable to create NetClientReplica object";
		return false;
	}
	if (replica->is_slave())
		net_client_replica->synchronize(replica);
	_replicas.append(QPair<Replica *, NetHandle *>(replica, nh));
	return true;
}
		
void ReplicaService::remove_all()
{
	for (int i = 0; i < _replicas.size(); i++)
		NetClientHandleFactory::instance()->destroy_handle(_replicas[i].second);
	_replicas.clear();
}

void ReplicaService::remove_replica(Replica *replica)
{
	for (int i = 0; i < _replicas.size(); i++) {
		if (_replicas[i].first == replica) {
			NetClientHandleFactory::instance()->destroy_handle(_replicas[i].second);
			_replicas.remove(i);
			break;
		}
	}
}