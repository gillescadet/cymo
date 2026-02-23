//Gilles Cadet (November 2009)

#include "cymo_group_service.h"

#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_client_group.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_group_manager.h"
#include "cymo_net_peer.h"
#include "cymo_event_manager.h"

namespace CYMO
{

	//GroupServiceWrapper
	class GroupServiceWrapper : public GroupServiceInterface
	{
	public:
		GroupServiceWrapper(AsynchronousMethodQueue *queue, GroupService *service) : ami(queue, service) {}

	public:		

		QVector<NetGroupID> get_active_groups(int group_type)
		{
			return ami.invoke(&GroupServiceInterface::get_active_groups, group_type);
		}

		QVector<int> get_active_types()
		{
			return ami.invoke(&GroupServiceInterface::get_active_types);
		}

		NetGroup *get_attached_group(int type, int peer_id)
		{
			return ami.invoke(&GroupServiceInterface::get_attached_group, type, peer_id);
		}
		
		NetGroup *get_group(NetGroupID group_id)
		{
			return ami.invoke(&GroupServiceInterface::get_group, group_id);
		}

		bool join_group(NetGroupID group_id)
		{
			return ami.invoke(&GroupServiceInterface::join_group, group_id);
		}
		
		bool quit_group(NetGroupID group_id)
		{
			return ami.invoke(&GroupServiceInterface::quit_group, group_id);
		}

		bool subscribe(int group_type)
		{
			return ami.invoke(&GroupServiceInterface::subscribe, group_type);
		}

	private:
		AsynchronousMethodInvoker<GroupServiceInterface> ami;
	};

}

using namespace CYMO;

//GroupService

GroupService::GroupService(const QString &name) : Service(name),
_initialised(false)
{
	_wrapper = new GroupServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

GroupService::~GroupService()
{
	_clear();
	delete _wrapper;
}

QStringList GroupService::accepted_events()
{
	return QStringList();
}

void GroupService::_clear()
{
}

void GroupService::event(Event *game_event)
{
}

void GroupService::get_statistics(KeyValueList &stats)
{
	//stats.insert("message_count", qNum(_message_count));
}

bool GroupService::initialise(const KeyValueList &params)
{
	if (_initialised)
		return true;
	const QString &group_class = params.value("group_class", "NetGroup");
	const QString &group_object = params.value("group_object", "group");
	_net_group = NULL;
	NetClass *c = NetClientClassFactory::instance()->get_class(group_class);
	if (c)
		_net_group = static_cast<NetClientGroup *>(c->get_object(group_object));
	if (!_net_group) { //if not alreaady created, try to create
		NetHandle *nh = NetClientHandleFactory::instance()->create_handle("cymo://master/" +  group_object + "?class=" + group_class);
		if (!nh) {
			_clear();
			qWarning() << "[GroupService::initialise] unable to create group handle";
			return false;
		}
		_net_group = static_cast<NetClientGroup *>(nh->object());
		if (!_net_group) {
			NetClientHandleFactory::instance()->destroy_handle(nh);		
			_clear();
			qWarning() << "[GroupService::initialise] unable to get group object";
			return false;
		}
	}
	_event_type_join_group = EventManager::instance()->get_type("join_group");
	_event_type_quit_group = EventManager::instance()->get_type("quit_group");
	_event_type_group_update = EventManager::instance()->get_type("group_update");
	_peer_id = NetPeer::instance()->get_peer_id();
	_group_manager = NetGroupManager::instance();
	_initialised = true;
	return true;
}

bool GroupService::is_started() const
{
	return _started;
}

GroupServiceInterface *GroupService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void GroupService::start()
{
	if (!_initialised)
		return;
	_started = true;
}

void GroupService::stop()
{
	if (!_initialised)
		return;
	_started = false;
}

void GroupService::update(float elapsed_time)
{
}

bool GroupService::join_group(NetGroupID group_id)
{
	if (!_started)
		return false;
	return _net_group->join_group(group_id);		
}

bool GroupService::quit_group(NetGroupID group_id)
{
	if (!_started)
		return false;
	return _net_group->quit_group(group_id);		
}

bool GroupService::subscribe(int group_type)
{
	if (!_started)
		return false;
	return _net_group->subscribe(group_type);		
}

QVector<NetGroupID> GroupService::get_active_groups(int group_type)
{
	if (!_started)
		return QVector<NetGroupID>();
	return _group_manager->get_active_groups(group_type);		
}

QVector<int> GroupService::get_active_types()
{
	if (!_started)
		return QVector<int>();
	return _group_manager->get_active_types();		
}

NetGroup *GroupService::get_group(NetGroupID group_id)
{
	if (!_started)
		return NULL;
	return _group_manager->get_group(group_id);		
}

NetGroup *GroupService::get_attached_group(int type, int peer_id)
{
	if (!_started)
		return NULL;
	return _group_manager->get_attached_group(type, peer_id);		
}