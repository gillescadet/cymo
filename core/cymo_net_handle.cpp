//Gilles Cadet (August 2009)

#include "cymo_net_handle.h"
#include "cymo_net_message_id.h"
#include "cymo_net_object.h"
#include "cymo_net_class.h"
#include "cymo_net_callback.h"
#include "cymo_net_message.h"
#include "cymo_system.h"

#include <QtDebug>
#include <QMetaType>
#include <QStringList>

#include "RakNetTypes.h"
#include "MessageIdentifiers.h"

//#define DEBUG_CYMO_NET_HANDLE

using namespace CYMO;

const QString NetHandle::SCHEME("cymo");

NetHandle::NetHandle(NetHandleID handle_id, int host_id, int channel) : 
_handle_id(handle_id), 
_host_id(host_id),
_channel(channel),
_object(NULL),
_data(NULL),
_next_call_time(-1)
{
#ifdef DEBUG_CYMO_NET_HANDLE
	qDebug() << "[NetHandle::NetHandle] handle_id=" + qNum(_handle_id);
#endif
	_reset_stats();
}

NetHandle::~NetHandle()
{
	if (_data) delete _data;
	detach_object();
#ifdef DEBUG_CYMO_NET_HANDLE
	qDebug() << "[NetHandle::~NetHandle] handle_id=" + qNum(_handle_id);
#endif
}

void NetHandle::attach_object(NetObject *object)
{
	detach_object();
	_object = object;
	_object->attach(this);
}

void NetHandle::detach_object()
{
	if (_object) {
		_object->detach(this);
		_object = NULL;
	}
}

NetClass *NetHandle::get_class()
{
	if (_object)
		return _object->get_class();
	return NULL;
}

QString NetHandle::get_class_name()
{
	if (_object)
		return _object->get_class()->name();
	return QString();
}

NetMethod *NetHandle::_init_method_call(QDataStream &ds, const QByteArray &sig)
{	
	const MessageID msg_id = ID_USER_PACKET_ENUM + NM_RPC_CALL;
	unsigned char method_index = 0x80; //text mode, do not query indexation
	NetMethod *method = NULL;
	if (_object) { //check for indexed method
		method = _object->get_class()->get_method(sig);
		if (method) { //registred method
			if (method->index() >= 0) //use valid method index
				method_index = method->index();
		}
		else if (sig[0] != '_') { //not a builin method -> first call of a normal method
			method = _object->get_class()->register_method(sig, -1, NP_HIGH, NR_RELIABLE_ORDERED, true);
			method_index = 0xFF; //query indexation
		}
	}
#if 1 //active timestamping
	if (method && method->use_timestamp()) { //add time stamp
		ds << (MessageID)ID_TIMESTAMP;
		if (_next_call_time == -1)
			ds << sys->current_time();
		else
			ds << _next_call_time;
	}
#endif
	_next_call_time = -1;
	ds << msg_id;
	ds << _handle_id;
	ds << method_index;
	if (method_index & 0x80)
		ds << sig;
	return method;
}

int NetHandle::on_call(const QByteArray &signature, int method_index, Time64 time, QDataStream &ds, int byte_count)
{	
	if (!_object) {
		qWarning("[NetHandle::on_call] No attached object");	
		return -1;	
	}	
	if (signature.left(1) == "_") { //builtin methods
		if (signature == "_on_register_method(QByteArray,int,int,int,bool)") {
			QByteArray method_signature;
			int method_index;
			int np;
			int nr;			
			bool use_timestamp;
			QByteArray ba;
			ds >> method_signature;
			ds >> method_index;
			ds >> np;
			ds >> nr;			
			ds >> use_timestamp;			
			Q_ASSERT_X(ds.status() == QDataStream::Ok, "NetHandle::on_call", "datastream error");
			_object->get_class()->register_method(method_signature, method_index, (NetPriority)np, (NetReliability)nr, use_timestamp);
			return 0;
		}
		if (signature == "_on_error(int,QByteArray)") {
			int err;
			QByteArray ba;
			ds >> err;
			ds >> ba;			
			Q_ASSERT_X(ds.status() == QDataStream::Ok, "NetHandle::on_call", "datastream error");
			return _object->on_error(err, ba);
		}
	}
	_received_byte_count += byte_count;
	_received_call_count++;
	NetCallbackBase *cb;
	if (method_index & 0x80) {
		cb = _object->get_class()->get_callback(signature); //text mode
#if 1 //active method indexation
		if (cb && method_index == 0xFF) //indexation required
			_send_method_info(signature, cb);
#endif
	}
	else
		cb = _object->get_class()->get_callback(method_index); //one byte mode
	if (cb) {		
#ifdef DEBUG_CYMO_NET_HANDLE
		qDebug() << "[NetHandle::on_call] " + QString(signature);
#endif
		NetMessage message;
		message.sender = this;
		message.send_time = time;
		return cb->execute(_object, &message, ds);
	}
	qCritical() << "[NetHandle::on_call] unknown signature " + signature;
	return -1;
}

bool NetHandle::_send_method_call(const QByteArray &signature, NetMethod *method, const QBuffer &buffer)
{
	_sended_byte_count += buffer.data().size();
	_sended_call_count++;
	bool call_success;
	if (method)
		call_success = NetPeer::instance()->send_data(buffer.data(), method->net_priotity(), method->net_reliability(), _channel, _host_id);
	else
		call_success = NetPeer::instance()->send_data(buffer.data(), NP_HIGH, NR_RELIABLE_ORDERED, _channel, _host_id);
	if (!call_success) {
		_sended_error_count++;
		qCritical() << "[NetHandle::_send_method_call] send data error while calling " + signature;
	}
	return call_success;
}

bool NetHandle::_send_method_info(const QByteArray &signature, const NetMethod *method)
{
	return call("_on_register_method", signature, method->index(), (int)method->net_priotity(), (int)method->net_reliability(), method->use_timestamp());
}

bool NetHandle::send_error(int error_code, const QByteArray &error_str)
{
	return call("_on_error", error_code, error_str);
}

void NetHandle::set_next_call_time(Time64 time)
{
	_next_call_time = time;
}

void NetHandle::_reset_stats()
{
	_sended_byte_count = 0;
	_sended_call_count = 0;
	_sended_error_count = 0;
	_received_byte_count = 0;
	_received_call_count = 0;
}