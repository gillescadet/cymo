//Gilles Cadet (August 2009)

#ifndef CYMO_NET_HANDLE_H
#define CYMO_NET_HANDLE_H

#include <QBuffer>
#include <QDataStream>
#include <QMetaType>
#include <QString>
#include <QStringList>

#include "cymo_core.h"
#include "cymo_net_class.h"
#include "cymo_net_handle_id.h"
#include "cymo_net_peer.h"

#define NET_HANDLE_CALL_STEP_DECLARE() \
	QStringList types; \
	QBuffer buf; \
	QDataStream ds(&buf);	

#define NET_HANDLE_CALL_STEP_INIT() \
	buf.open(QIODevice::WriteOnly); \
	const QByteArray sig = NetClass::make_signature(name, types); \
	NetMethod *method = _init_method_call(ds, sig);

#define NET_HANDLE_CALL_STEP_SEND() \
	return _send_method_call(sig, method, buf);

namespace CYMO
{

	class NetMethod;
	class NetObject;

	//NetHandle
	class CYMO_CORE_API NetHandle
	{ 	
	public:
		static const QString SCHEME;

	public:		
		void attach_object(NetObject *object);
		void detach_object();
		int channel() const { return _channel; }
		NetClass *get_class();
		QString get_class_name();
		NetHandleID handle_id() const { return _handle_id; }		
		int host_id() const { return _host_id; }		
		NetObject *object() { return _object; }
		template <class NET_HANDLE_DATA>
		NET_HANDLE_DATA *data() { if (!_data) _data = new NET_HANDLE_DATA; return reinterpret_cast<NET_HANDLE_DATA *>(_data); }

	public:
		void set_next_call_time(Time64 time);

	public:
		bool call(const QString &name) { //0 arg
			NET_HANDLE_CALL_STEP_DECLARE();
			NET_HANDLE_CALL_STEP_INIT();
			NET_HANDLE_CALL_STEP_SEND();		
		}

		template<typename T1>
		bool call(const QString &name, T1 a1) { //1 arg
			NET_HANDLE_CALL_STEP_DECLARE();
			types.append(QMetaType::typeName(qMetaTypeId<T1>()));
			NET_HANDLE_CALL_STEP_INIT();
			ds << a1;
			NET_HANDLE_CALL_STEP_SEND();		
		}
		template<typename T1, typename T2>
		bool call(const QString &name, T1 a1, T2 a2) { //2 args
			NET_HANDLE_CALL_STEP_DECLARE();
			types.append(QMetaType::typeName(qMetaTypeId<T1>()));
			types.append(QMetaType::typeName(qMetaTypeId<T2>()));
			NET_HANDLE_CALL_STEP_INIT();
			ds << a1;
			ds << a2;
			NET_HANDLE_CALL_STEP_SEND();
		}
		template<typename T1, typename T2, typename T3>
		bool call(const QString &name, T1 a1, T2 a2, T3 a3) { //3 args
			NET_HANDLE_CALL_STEP_DECLARE();
			types.append(QMetaType::typeName(qMetaTypeId<T1>()));
			types.append(QMetaType::typeName(qMetaTypeId<T2>()));
			types.append(QMetaType::typeName(qMetaTypeId<T3>()));
			NET_HANDLE_CALL_STEP_INIT();
			ds << a1;
			ds << a2;
			ds << a3;
			NET_HANDLE_CALL_STEP_SEND();
		}
		template<typename T1, typename T2, typename T3, typename T4>
		bool call(const QString &name, T1 a1, T2 a2, T3 a3, T4 a4) { //4 args
			NET_HANDLE_CALL_STEP_DECLARE();
			types.append(QMetaType::typeName(qMetaTypeId<T1>()));
			types.append(QMetaType::typeName(qMetaTypeId<T2>()));
			types.append(QMetaType::typeName(qMetaTypeId<T3>()));
			types.append(QMetaType::typeName(qMetaTypeId<T4>()));
			NET_HANDLE_CALL_STEP_INIT();
			ds << a1;
			ds << a2;
			ds << a3;
			ds << a4;
			NET_HANDLE_CALL_STEP_SEND();
		}
		template<typename T1, typename T2, typename T3, typename T4, typename T5>
		bool call(const QString &name, T1 a1, T2 a2, T3 a3, T4 a4, T5 a5) { //5 args
			NET_HANDLE_CALL_STEP_DECLARE();
			types.append(QMetaType::typeName(qMetaTypeId<T1>()));
			types.append(QMetaType::typeName(qMetaTypeId<T2>()));
			types.append(QMetaType::typeName(qMetaTypeId<T3>()));
			types.append(QMetaType::typeName(qMetaTypeId<T4>()));
			types.append(QMetaType::typeName(qMetaTypeId<T5>()));
			NET_HANDLE_CALL_STEP_INIT();
			ds << a1;
			ds << a2;
			ds << a3;
			ds << a4;
			ds << a5;
			NET_HANDLE_CALL_STEP_SEND();
		}

		int on_call(const QByteArray &signature, int method_index, Time64 time, QDataStream &ds, int byte_count);
		bool send_error(int error_code, const QByteArray &error_str);

	private:
		NetHandle(NetHandleID handle_id, int host_id, int channel);
		virtual ~NetHandle();

	private:
		NetMethod *_init_method_call(QDataStream &ds, const QByteArray &sig);
		void _reset_stats();
		bool _send_method_call(const QByteArray &signature, NetMethod *method, const QBuffer &buffer);
		bool _send_method_info(const QByteArray &signature, const NetMethod *method);

	private:
		NetHandleID _handle_id;	
		int _host_id;
		int _channel;
		NetObject *_object;
		void *_data;
		Time64 _next_call_time;
		int _sended_byte_count;
		int _sended_call_count;
		int _sended_error_count;
		int _received_byte_count;
		int _received_call_count;

		friend class NetHandleFactory;
		friend class NetClientHandleFactory;
		friend class NetServerHandleFactory;
	};

}

#endif //CYMO_NET_HANDLE_H
