//Gilles Cadet (August 2009)

#include "cymo_net_callback_factory.h"

#define OLD_CALLBACK_DURATION 1000

using namespace CYMO;

//NetCallbackFactory

SingletonBase *Singleton<NetCallbackFactory>::_instance = NULL;

NetCallbackFactory::NetCallbackFactory()
{
	_call_id = 0;
	_base_time.start();
}

NetCallbackFactory::~NetCallbackFactory()
{
	qDeleteAll(_callbacks);
	qDeleteAll(_old_callbacks);
}

int NetCallbackFactory::execute_and_destroy_callback(CallbackID call_id, const QByteArray &ba)
{
	const int cur_date = _base_time.elapsed();
	//search in fresh queue
	for (QQueue<NetCallbackBase *>::iterator it = _callbacks.begin(); it != _callbacks.end(); it++) {
		if ((*it)->call_id() == call_id) {
			const int ret = (*it)->execute(ba);
			delete *it;
			_callbacks.erase(it);			
			return ret;
		} 
		else if (cur_date - (*it)->date() >= OLD_CALLBACK_DURATION) {
			_old_callbacks.enqueue(*it);
			_callbacks.erase(it);
		}
	}
	//search in old queue
	for (QQueue<NetCallbackBase *>::iterator it = _old_callbacks.begin(); it != _old_callbacks.end(); it++) {
		if ((*it)->call_id() == call_id) {
			const int ret = (*it)->execute(ba);
			delete *it;
			_old_callbacks.erase(it);			
			return ret;
		} 	
	}
	return -1;
}

CallbackID NetCallbackFactory::_next_call_id()
{
	return _call_id++;
}