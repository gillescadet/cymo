//Gilles Cadet (August 2009)

#ifndef CYMO_NET_CLASS_H
#define CYMO_NET_CLASS_H

#include "cymo_core.h"
#include "cymo_net_handle_id.h"
#include "cymo_net_callback.h"

#include <QVector>
#include <QHash>
#include <QMetaType>
#include <QMutex>
#include <QString>
#include <QStringList>

namespace CYMO
{

	class NetMethod;
	class NetObject;

	//NetClass
	class CYMO_CORE_API NetClass
	{
	public:
		static QByteArray make_signature(const QString &name, const QStringList &types);

	public:
		NetCallbackBase *get_callback(int index) const;
		NetCallbackBase *get_callback(const QByteArray &name) const;		
		NetObject *get_object(const QString &name);
		int get_object_count() const;
		NetMethod *get_method(const QByteArray &signature);
		NetObject *create_object(const QString &name);
		void destroy_object(NetObject *object);
		QString name() const { return _name; }

	public:
		NetMethod *register_method(const QByteArray &signature, int index, NetPriority np, NetReliability nr, bool use_timestamp);

	protected:
		virtual NetObject *new_object(const QString &name) = 0;		

	protected:
		void _add_callback(const QString &name, const QStringList &types, NetCallbackBase *callback);

	protected:
		NetClass(const QString &name);
		virtual ~NetClass();

	private:				
		const QString _name;
		QHash<QString, NetObject *> _objects;
		QVector<NetCallbackBase *> _callbacks;
		QHash<QByteArray, NetCallbackBase *> _callback_names;
		QHash<QByteArray, NetMethod *> _methods;
		QMutex _mutex_method;
		
		friend class NetClassFactory;
	};

	//NetClassSpecific
	template <class NET_OBJECT>
	class NetClassSpecific : public NetClass
	{
	public:
		//0 arg
		void register_callback(const QString &name, int (NET_OBJECT::*method)(NetMessage *message), 
			NetPriority np = NP_HIGH, NetReliability nr = NR_RELIABLE_ORDERED, bool use_timestamp = false) {
				_add_callback(name, QStringList(), new NetCallback<NET_OBJECT>(method, np, nr, use_timestamp));
		}
		template<typename T1> //1 arg
		void register_callback(const QString &name, int (NET_OBJECT::*method)(NetMessage *message, T1 p1), 
			NetPriority np = NP_HIGH, NetReliability nr = NR_RELIABLE_ORDERED, bool use_timestamp = false) {
				QStringList types;
				types.append(QMetaType::typeName(qMetaTypeId<T1>()));			
				_add_callback(name, types, new NetCallback<NET_OBJECT, T1>(method, np, nr, use_timestamp));
		}
		template<typename T1, typename T2> //2 args
		void register_callback(const QString &name, int (NET_OBJECT::*method)(NetMessage *message, T1 p1, T2 p2), 
			NetPriority np = NP_HIGH, NetReliability nr = NR_RELIABLE_ORDERED, bool use_timestamp = false) {
				QStringList types;
				types.append(QMetaType::typeName(qMetaTypeId<T1>()));			
				types.append(QMetaType::typeName(qMetaTypeId<T2>()));			
				_add_callback(name, types, new NetCallback<NET_OBJECT, T1, T2>(method, np, nr, use_timestamp));
		}
		template<typename T1, typename T2, typename T3> //3 args
		void register_callback(const QString &name, int (NET_OBJECT::*method)(NetMessage *message, T1 p1, T2 p2, T3 p3), 
			NetPriority np = NP_HIGH, NetReliability nr = NR_RELIABLE_ORDERED, bool use_timestamp = false) {
				QStringList types;
				types.append(QMetaType::typeName(qMetaTypeId<T1>()));
				types.append(QMetaType::typeName(qMetaTypeId<T2>()));
				types.append(QMetaType::typeName(qMetaTypeId<T3>()));
				_add_callback(name, types, new NetCallback<NET_OBJECT, T1, T2, T3>(method, np, nr, use_timestamp));
		}
		template<typename T1, typename T2, typename T3, typename T4> //4 args
		void register_callback(const QString &name, int (NET_OBJECT::*method)(NetMessage *message, T1 p1, T2 p2, T3 p3, T4 p4), 
			NetPriority np = NP_HIGH, NetReliability nr = NR_RELIABLE_ORDERED, bool use_timestamp = false) {
				QStringList types;
				types.append(QMetaType::typeName(qMetaTypeId<T1>()));
				types.append(QMetaType::typeName(qMetaTypeId<T2>()));
				types.append(QMetaType::typeName(qMetaTypeId<T3>()));
				types.append(QMetaType::typeName(qMetaTypeId<T4>()));
				_add_callback(name, types, new NetCallback<NET_OBJECT, T1, T2, T3, T4>(method, np, nr, use_timestamp));
		}
		template<typename T1, typename T2, typename T3, typename T4, typename T5> //5 args
		void register_callback(const QString &name, int (NET_OBJECT::*method)(NetMessage *message, T1 p1, T2 p2, T3 p3, T4 p4, T5 p5), 
			NetPriority np = NP_HIGH, NetReliability nr = NR_RELIABLE_ORDERED, bool use_timestamp = false) {
				QStringList types;
				types.append(QMetaType::typeName(qMetaTypeId<T1>()));
				types.append(QMetaType::typeName(qMetaTypeId<T2>()));
				types.append(QMetaType::typeName(qMetaTypeId<T3>()));
				types.append(QMetaType::typeName(qMetaTypeId<T4>()));
				types.append(QMetaType::typeName(qMetaTypeId<T5>()));
				_add_callback(name, types, new NetCallback<NET_OBJECT, T1, T2, T3, T4, T5>(method, np, nr, use_timestamp));
		}

	protected:
		NET_OBJECT *new_object(const QString &name)
		{ 
			return new NET_OBJECT(name); 
		}

	private:
		NetClassSpecific(const QString &name) : NetClass(name) {}

		friend class NetClassFactory;
	};

}

#endif //CYMO_NET_CLASS_H