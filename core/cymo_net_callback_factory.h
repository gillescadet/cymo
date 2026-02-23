//Gilles Cadet (August 2009)

#ifndef CYMO_NET_CALLBACK_FACTORY_H
#define CYMO_NET_CALLBACK_FACTORY_H

#include "cymo_core.h"
#include "cymo_singleton.h"

#include <QQueue>
#include <QTime>

namespace CYMO
{

	//NetCallbackFactory
	class CYMO_CORE_API NetCallbackFactory : public Singleton<NetCallbackFactory>
	{
	public:
		NetCallbackFactory();
		virtual ~NetCallbackFactory();

	public:
		template <class CLASS, typename T1>
		CallbackID create_callback(CLASS *instance, int (CLASS::*method) (T1 p1)) {
			NetCallbackBase *cb = new NetCallback<CLASS, T1>(instance, method, _next_call_id(), _base_time.elapsed());
			_callbacks.enqueue(cb);
			return cb->call_id();
		}

	public:
		int execute_and_destroy_callback(CallbackID call_id, const QByteArray &ba);

	private:
		CallbackID _next_call_id();

	private:
		QQueue<NetCallbackBase *> _callbacks;
		QQueue<NetCallbackBase *> _old_callbacks;
		CallbackID _call_id;
		QTime _base_time;
	};

}

#endif //CYMO_NET_CALLBACK_FACTORY_H