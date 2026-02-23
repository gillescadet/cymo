//Gilles Cadet (August 2009)

#ifndef CYMO_NET_CALLBACK_H
#define CYMO_NET_CALLBACK_H

#include "cymo_core.h"

#include "cymo_net_method.h"

#include <QDataStream>

namespace CYMO
{

	class NetMessage;

	//NetCallbackBase
	class CYMO_CORE_API NetCallbackBase : public NetMethod
	{
	public:
		virtual int execute(void *instance, NetMessage *message, QDataStream &ds) = 0;

	protected:
		NetCallbackBase(NetPriority np, NetReliability nr, bool use_time_stamp) : NetMethod(-1, np, nr, use_time_stamp) {}
		virtual ~NetCallbackBase() {}

		friend class NetClass;
	};
	
	//NetCallback: 5 arguments
	template <class CLASS, typename T1 = void, typename T2 = void, typename T3 = void, typename T4 = void, typename T5 = void>
	class NetCallback : public NetCallbackBase
	{
		typedef int (CLASS::*METHOD) (NetMessage *, T1, T2, T3, T4, T5);
	
	public:
		NetCallback(METHOD method, NetPriority np, NetReliability nr, bool use_timestamp) : NetCallbackBase(np, nr, use_timestamp), _method(method) {}
	
	public:
		int execute(void *instance, NetMessage *message, QDataStream &ds) {
			T1 a1;
			T2 a2;
			T3 a3;
			T4 a4;
			T5 a5;
			ds >> a1;			
			ds >> a2;			
			ds >> a3;			
			ds >> a4;
			ds >> a5;
			Q_ASSERT_X(ds.status() == QDataStream::Ok, "NetCallback 5", "datastream error");
			return (reinterpret_cast<CLASS *>(instance)->*_method)(message, a1, a2, a3, a4, a5);
		}

	private:
		METHOD _method;
	};	

	//NetCallback: 4 arguments
	template <class CLASS, typename T1, typename T2, typename T3, typename T4>
	class NetCallback<CLASS, T1, T2, T3, T4> : public NetCallbackBase
	{
		typedef int (CLASS::*METHOD) (NetMessage *, T1, T2, T3, T4);

	public:
		NetCallback(METHOD method, NetPriority np, NetReliability nr, bool use_timestamp) : NetCallbackBase(np, nr, use_timestamp), _method(method) {}

	public:
		int execute(void *instance, NetMessage *message, QDataStream &ds) {
			T1 a1;
			T2 a2;
			T3 a3;
			T4 a4;
			ds >> a1;
			ds >> a2;
			ds >> a3;
			ds >> a4;
			Q_ASSERT_X(ds.status() == QDataStream::Ok, "NetCallback 4", "datastream error");
			return (reinterpret_cast<CLASS *>(instance)->*_method)(message, a1, a2, a3, a4);
		}

	private:
		METHOD _method;
	};	

	//NetCallback: 3 arguments
	template <class CLASS, typename T1, typename T2, typename T3>
	class NetCallback<CLASS, T1, T2, T3> : public NetCallbackBase
	{
		typedef int (CLASS::*METHOD) (NetMessage *, T1, T2, T3);

	public:
		NetCallback(METHOD method, NetPriority np, NetReliability nr, bool use_timestamp) : NetCallbackBase(np, nr, use_timestamp), _method(method) {}

	public:
		int execute(void *instance, NetMessage *message, QDataStream &ds) {
			T1 a1;
			T2 a2;
			T3 a3;
			ds >> a1;
			ds >> a2;
			ds >> a3;
			Q_ASSERT_X(ds.status() == QDataStream::Ok, "NetCallback 3", "datastream error");
			return (reinterpret_cast<CLASS *>(instance)->*_method)(message, a1, a2, a3);
		}

	private:
		METHOD _method;
	};	

	//NetCallback: 2 arguments
	template <class CLASS, typename T1, typename T2>
	class NetCallback<CLASS, T1, T2> : public NetCallbackBase
	{
		typedef int (CLASS::*METHOD) (NetMessage *, T1, T2);
	
	public:
		NetCallback(METHOD method, NetPriority np, NetReliability nr, bool use_timestamp) : NetCallbackBase(np, nr, use_timestamp), _method(method) {}
	
	public:
		int execute(void *instance, NetMessage *message, QDataStream &ds) {
			T1 a1;
			T2 a2;
			ds >> a1;
			ds >> a2;
			Q_ASSERT_X(ds.status() == QDataStream::Ok, "NetCallback 2", "datastream error");
			return (reinterpret_cast<CLASS *>(instance)->*_method)(message, a1, a2);
		}

	private:
		METHOD _method;
	};	

	//NetCallback: 1 argument
	template <class CLASS, typename T1>
	class NetCallback<CLASS, T1> : public NetCallbackBase
	{
		typedef int (CLASS::*METHOD) (NetMessage *, T1);
	
	public:
		NetCallback(METHOD method, NetPriority np, NetReliability nr, bool use_timestamp) : NetCallbackBase(np, nr, use_timestamp), _method(method) {}
	
	public:
		int execute(void *instance, NetMessage *message, QDataStream &ds) {
			T1 a1;
			ds >> a1;
			Q_ASSERT_X(ds.status() == QDataStream::Ok, "NetCallback 1", "datastream error");
			return (reinterpret_cast<CLASS *>(instance)->*_method)(message, a1);
		}

	private:
		METHOD _method;
	};	

	//NetCallback: 0 argument
	template <class CLASS>
	class NetCallback<CLASS> : public NetCallbackBase
	{
		typedef int (CLASS::*METHOD) (NetMessage *);
	
	public:
		NetCallback(METHOD method, NetPriority np, NetReliability nr, bool use_timestamp) : NetCallbackBase(np, nr, use_timestamp), _method(method) {}

	public:
		int execute(void *instance, NetMessage *message, QDataStream &ds) {
			return (reinterpret_cast<CLASS *>(instance)->*_method)(message);
		}

	private:
		METHOD _method;
	};
}

#endif //CYMO_NET_CALLBACK_H