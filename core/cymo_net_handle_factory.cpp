//Gilles Cadet (September 2009)

#include "cymo_net_handle_factory.h"
#include "cymo_net_handle.h"
#include "cymo_net_message_id.h"
#include "cymo_net_peer.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_object.h"

#include <QCoreApplication>
#include <QtDebug>
#include <QUrl>

#include "RakNetTypes.h"
#include "MessageIdentifiers.h"

//#define DEBUG_NET_HANDLE_FACTORY

using namespace CYMO;

//NetHandleFactory

NetHandleFactory::NetHandleFactory() : _next_channel(0)
{
}

NetHandleFactory::~NetHandleFactory()
{
	QList<NetHandle *> handles = _handles.values();
	for (int i = 0; i < handles.size(); i++)
		delete handles[i];
}

//Gilles Cadet (October 2009)
//TODO: check if thead-safety is needed
NetHandle *NetHandleFactory::get_first_handle()
{
	_it = _handles.begin();
	return get_next_handle();
}

//Gilles Cadet (October 2009)
//TODO: check if thead-safety is needed
NetHandle *NetHandleFactory::get_next_handle() //not thread-safe
{
	if (_it != _handles.end())
		return _it++.value();
	return NULL;
}

int NetHandleFactory::get_handle_count() const
{
	return _handles.size();
}

NetHandle *NetHandleFactory::get_handle(NetHandleID handle_id)
{
	return _handles.value((int)handle_id, NULL);
}

int NetHandleFactory::_get_next_channel()
{
	return 1 + (_next_channel++ % 8);
}

void NetHandleFactory::get_stats(KeyValueList &stat_list)
{
	for (QHash<int, NetHandle *>::Iterator it = _handles.begin(); it != _handles.end(); ++it) {
		NetHandle *nh = it.value();
		QString key;
		if (nh->object())
			key = nh->object()->short_name();
		else
			key = qNum(nh->handle_id());
		if (nh->_received_call_count) {
			stat_list.insert(key + "_received_call", qNum(nh->_received_call_count));
			stat_list.insert(key + "_received__byte", qNum(nh->_received_byte_count));
		}
		if (nh->_sended_call_count) {
			stat_list.insert(key + "_sended_call", qNum(nh->_sended_call_count));
			stat_list.insert(key + "_sended_error", qNum(nh->_sended_error_count));
			stat_list.insert(key + "_sended_byte", qNum(nh->_sended_byte_count));			
		}
		//nh->_reset_stats();
	}
}

//NetClientHandleFactory

template<>
NetClientHandleFactory *Singleton<NetClientHandleFactory>::_instance = NULL;

NetClientHandleFactory::NetClientHandleFactory() :
_next_index(0)
{
}

NetClientHandleFactory::~NetClientHandleFactory()
{
}

NetHandle *NetClientHandleFactory::create_handle(const QString &ressource_name)
{
	const int peer_id = NetPeer::instance()->get_peer_id();
	if (peer_id < 0) {
		qWarning("[NetHandleFactory::create_client_handle] net peer undefined");
		return NULL;
	}		
	//check url
	QUrl url(ressource_name);
	if (url.scheme() != NetHandle::SCHEME) { 
		qWarning() << "[NetHandleFactory::create_client_handle] not valid scheme: " + url.scheme();
		return NULL;
	}
	const int host_id = NetPeer::instance()->get_peer_id(url.host());
	if (host_id < 0) {
		qWarning() << "[NetHandleFactory::create_client_handle] not defined host: " + url.host();
		return NULL;
	}
	//create local handle
	const NetHandleID handle_id = NetHandleID(peer_id, _next_index++);
	NetHandle *nh = new NetHandle(handle_id, host_id, _get_next_channel());
	_handles.insert((int)handle_id, nh);	
	//create local object
	QString path = QCoreApplication::instance()->applicationDirPath() + url.path();
	QString class_name = url.queryItemValue("class");
	NetClass *c = NetClientClassFactory::instance()->get_class(class_name);
	if (c) { //client class is not required (instead server class)
		NetObject *object = c->get_object(path);
		if (!object)
			object = c->create_object(path);
		nh->attach_object(object);
	}
	//send object creation to server
	if (!NetPeer::instance()->send_create_object(nh, ressource_name)) {
		destroy_handle(nh);
		return NULL;
	}
#ifdef DEBUG_NET_HANDLE_FACTORY
	qDebug() << "[NetClientHandleFactory::create_handle] Server handle (peer " + 
			qNum(handle_id.peer_id()) + ", index " + 
			qNum(handle_id.index()) + 
			") created for " + ressource_name;
#endif
	return nh;
}

void NetClientHandleFactory::destroy_handle(NetHandle *handle)
{
	//send object deletion to server
	NetPeer::instance()->send_destroy_object(handle);
	const NetHandleID handle_id = handle->handle_id();
	//local deletion
	_handles.remove((int)handle_id);
	delete handle;
#ifdef DEBUG_NET_HANDLE_FACTORY
	qDebug() << "[NetClientHandleFactory::destroy_handle] Server handle (peer " + 
			qNum(handle_id.peer_id()) + ", index " + 
			qNum(handle_id.index());
#endif
}

//NetServerHandleFactory

template<>
NetServerHandleFactory *Singleton<NetServerHandleFactory>::_instance = NULL;

NetServerHandleFactory::NetServerHandleFactory()
{
}

NetServerHandleFactory::~NetServerHandleFactory()
{
}

NetHandle *NetServerHandleFactory::create_handle(NetHandleID handle_id, const QString &ressource_name)
{
	if (_handles.contains((int)handle_id)) {
		qCritical() << "[NetServerHandleFactory::create_handle] client handle already created for " + ressource_name;
		return NULL;
	}
	//create server object
	QUrl url(ressource_name);
	QString path = QCoreApplication::instance()->applicationDirPath() + url.path();
	QString class_name = url.queryItemValue("class");
	NetClass *c = NetServerClassFactory::instance()->get_class(class_name);
	if (!c) {
		qCritical() << "[NetServerHandleFactory::create_handle] unknown class " + class_name;
		return NULL;
	}
	NetObject *object = c->get_object(path);
	if (!object) 
		object = c->create_object(path);
	//create server handle
	NetHandle *nh = new NetHandle(handle_id, handle_id.peer_id(), _get_next_channel());
	nh->attach_object(object);
	_handles.insert((int)handle_id, nh);
#ifdef DEBUG_NET_HANDLE_FACTORY
	qDebug() << "[NetServerHandleFactory::create_handle] Server handle (peer " + 
			qNum(handle_id.peer_id()) + ", index " + 
			qNum(handle_id.index()) + 
			") created for " + ressource_name;
#endif
	return nh;
}

void NetServerHandleFactory::destroy_handle(NetHandle *handle)
{
	Q_ASSERT_X(handle, "NetServerHandleFactory::destroy_handle", "NULL handle");
	const NetHandleID handle_id = handle->handle_id();
#ifdef DEBUG_NET_HANDLE_FACTORY
	qDebug() << "[NetServerHandleFactory::destroy_handle] Server handle (peer " + 
			qNum(handle_id.peer_id()) + ", index " + 
			qNum(handle_id.index());
#endif
	_handles.remove((int)handle_id);
	delete handle;
}

void NetServerHandleFactory::remove_peer(int peer_id)
{
	QList<int> handle_ids = _handles.keys();
	for (int i = 0; i < handle_ids.size(); i++) {
		const NetHandleID handle_id(handle_ids[i]);
		if (handle_id.peer_id() == peer_id)
			destroy_handle(get_handle(handle_id));
	}
}