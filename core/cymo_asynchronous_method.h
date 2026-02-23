//Gilles Cadet (December 2009)

#ifndef CYMO_ASYNCHRONOUS_METHOD_H
#define CYMO_ASYNCHRONOUS_METHOD_H

#include "cymo_core.h"

#include <QMutex>
#include <QWaitCondition>
#include <QThread>

namespace CYMO
{
	class AsynchronousMethodBase;

	//AsynchronousMethodQueue
	class CYMO_CORE_API AsynchronousMethodQueue
	{
	public:
		virtual void enqueue(const AsynchronousMethodBase *asynchronous_method) = 0;
	};

	//AsynchronousMethodBase
	class CYMO_CORE_API AsynchronousMethodBase
	{
	public:
		AsynchronousMethodBase(AsynchronousMethodQueue *queue);

	public:
		virtual void execute() const = 0;

	protected:
		void _enqueue() const;
		void _enqueue_and_wait() const;
		void _wake_up() const;

	private:
		AsynchronousMethodQueue *_queue;
		mutable QMutex _wait_mutex;
		mutable QWaitCondition _wait_condition;
	};

	//AsynchronousMethod: return + 6 arguments
	template<class CLASS, typename TR, typename T1 = void, typename T2 = void, typename T3 = void, typename T4 = void, typename T5 = void, typename T6 = void>
	class AsynchronousMethod : AsynchronousMethodBase
	{
		typedef TR (CLASS::*METHOD) (T1, T2, T3, T4, T5, T6);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2, T3 a3, T4 a4, T5 a5, T6 a6) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2), _a3(a3), _a4(a4), _a5(a5), _a6(a6) {}

	public:
		TR get() const { _enqueue_and_wait(); return _r; }
		void execute() const { _r = (_instance->*_method)(_a1, _a2, _a3, _a4, _a5, _a6); _wake_up(); }

	private:
		CLASS *_instance;
		METHOD _method;		
		mutable TR _r;
		T1 _a1; T2 _a2; T3 _a3; T4 _a4; T5 _a5;	T6 _a6;		
	};

	//AsynchronousMethod: return + 5 arguments
	template<class CLASS, typename TR, typename T1, typename T2, typename T3, typename T4, typename T5>
	class AsynchronousMethod<CLASS, TR, T1, T2, T3, T4, T5> : AsynchronousMethodBase
	{
		typedef TR (CLASS::*METHOD) (T1, T2, T3, T4, T5);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2, T3 a3, T4 a4, T5 a5) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2), _a3(a3), _a4(a4), _a5(a5) {}

	public:
		TR get() const { _enqueue_and_wait(); return _r; }
		void execute() const { _r = (_instance->*_method)(_a1, _a2, _a3, _a4, _a5); _wake_up(); }

	private:
		CLASS *_instance;
		METHOD _method;		
		mutable TR _r;
		T1 _a1; T2 _a2; T3 _a3; T4 _a4; T5 _a5;		
	};

	//AsynchronousMethod: return + 4 arguments
	template<class CLASS, typename TR, typename T1, typename T2, typename T3, typename T4>
	class AsynchronousMethod<CLASS, TR, T1, T2, T3, T4> : AsynchronousMethodBase
	{
		typedef TR (CLASS::*METHOD) (T1, T2, T3, T4);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2, T3 a3, T4 a4) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2), _a3(a3), _a4(a4) {}

	public:
		TR get() const { _enqueue_and_wait(); return _r; }
		void execute() const { _r = (_instance->*_method)(_a1, _a2, _a3, _a4); _wake_up(); }

	private:
		CLASS *_instance;
		METHOD _method;		
		mutable TR _r;
		T1 _a1; T2 _a2; T3 _a3; T4 _a4;
	};

	//AsynchronousMethod: return + 3 arguments
	template<class CLASS, typename TR, typename T1, typename T2, typename T3>
	class AsynchronousMethod<CLASS, TR, T1, T2, T3> : AsynchronousMethodBase
	{
		typedef TR (CLASS::*METHOD) (T1, T2, T3);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2, T3 a3) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2), _a3(a3) {}

	public:
		TR get() const { _enqueue_and_wait(); return _r; }
		void execute() const { _r = (_instance->*_method)(_a1, _a2, _a3); _wake_up(); }

	private:
		CLASS *_instance;
		METHOD _method;		
		mutable TR _r;
		T1 _a1; T2 _a2; T3 _a3;
	};

	//AsynchronousMethod: return + 2 arguments
	template<class CLASS, typename TR, typename T1, typename T2>
	class AsynchronousMethod<CLASS, TR, T1, T2> : AsynchronousMethodBase
	{
		typedef TR (CLASS::*METHOD) (T1, T2);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2) {}

	public:
		TR get() const { _enqueue_and_wait(); return _r; }
		void execute() const { _r = (_instance->*_method)(_a1, _a2); _wake_up(); }

	private:
		CLASS *_instance;
		METHOD _method;		
		mutable TR _r;
		T1 _a1; T2 _a2;
	};

	//AsynchronousMethod: return + 1 argument
	template<class CLASS, typename TR, typename T1>
	class AsynchronousMethod<CLASS, TR, T1> : AsynchronousMethodBase
	{
		typedef TR (CLASS::*METHOD) (T1);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1) {}

	public:
		TR get() const { _enqueue_and_wait(); return _r; }
		void execute() const { _r = (_instance->*_method)(_a1); _wake_up(); }

	private:
		CLASS *_instance;
		METHOD _method;		
		mutable TR _r;
		T1 _a1;
	};

	//AsynchronousMethod: return + 0 argument
	template<class CLASS, typename TR>
	class AsynchronousMethod<CLASS, TR> : AsynchronousMethodBase
	{
		typedef TR (CLASS::*METHOD) (void);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method) : AsynchronousMethodBase(queue), _instance(instance), _method(method) {}

	public:
		TR get() const { _enqueue_and_wait(); return _r; }
		void execute() const { _r = (_instance->*_method)(); _wake_up(); }

	private:
		CLASS *_instance;
		METHOD _method;		
		mutable TR _r;
	};

	//AsynchronousMethod: void + 6 arguments
	template<class CLASS, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
	class AsynchronousMethod<CLASS, void, T1, T2, T3, T4, T5, T6> : AsynchronousMethodBase
	{
		typedef void (CLASS::*METHOD) (T1, T2, T3, T4, T5, T6);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2, T3 a3, T4 a4, T5 a5, T6 a6) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2), _a3(a3), _a4(a4), _a5(a5), _a6(a6) { _enqueue(); }

	public:
		void execute() const { (_instance->*_method)(_a1, _a2, _a3, _a4, _a5, _a6); delete this; }

	private:
		CLASS *_instance;
		METHOD _method;		
		T1 _a1; T2 _a2; T3 _a3; T4 _a4; T5 _a5;	T5 _a6;
	};

	//AsynchronousMethod: void + 5 arguments
	template<class CLASS, typename T1, typename T2, typename T3, typename T4, typename T5>
	class AsynchronousMethod<CLASS, void, T1, T2, T3, T4, T5> : AsynchronousMethodBase
	{
		typedef void (CLASS::*METHOD) (T1, T2, T3, T4, T5);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2, T3 a3, T4 a4, T5 a5) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2), _a3(a3), _a4(a4), _a5(a5) { _enqueue(); }

	public:
		void execute() const { (_instance->*_method)(_a1, _a2, _a3, _a4, _a5); delete this; }

	private:
		CLASS *_instance;
		METHOD _method;		
		T1 _a1; T2 _a2; T3 _a3; T4 _a4; T5 _a5;		
	};

	//AsynchronousMethod: void + 4 arguments
	template<class CLASS, typename T1, typename T2, typename T3, typename T4>
	class AsynchronousMethod<CLASS, void, T1, T2, T3, T4> : AsynchronousMethodBase
	{
		typedef void (CLASS::*METHOD) (T1, T2, T3, T4);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2, T3 a3, T4 a4) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2), _a3(a3), _a4(a4) { _enqueue(); }

	public:
		void execute() const { (_instance->*_method)(_a1, _a2, _a3, _a4); delete this; }

	private:
		CLASS *_instance;
		METHOD _method;		
		T1 _a1; T2 _a2; T3 _a3; T4 _a4;
	};

	//AsynchronousMethod: void + 3 arguments
	template<class CLASS, typename T1, typename T2, typename T3>
	class AsynchronousMethod<CLASS, void, T1, T2, T3> : AsynchronousMethodBase
	{
		typedef void (CLASS::*METHOD) (T1, T2, T3);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2, T3 a3) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2), _a3(a3) { _enqueue(); }

	public:
		void execute() const { (_instance->*_method)(_a1, _a2, _a3); delete this; }

	private:
		CLASS *_instance;
		METHOD _method;		
		T1 _a1; T2 _a2; T3 _a3;
	};

	//AsynchronousMethod: void + 2 arguments
	template<class CLASS, typename T1, typename T2>
	class AsynchronousMethod<CLASS, void, T1, T2> : AsynchronousMethodBase
	{
		typedef void (CLASS::*METHOD) (T1, T2);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1, T2 a2) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1), _a2(a2) { _enqueue(); }

	public:
		void execute() const { (_instance->*_method)(_a1, _a2); delete this; }

	private:
		CLASS *_instance;
		METHOD _method;		
		T1 _a1; T2 _a2;
	};

	//AsynchronousMethod: void + 1 argument
	template<class CLASS, typename T1>
	class AsynchronousMethod<CLASS, void, T1> : AsynchronousMethodBase
	{
		typedef void (CLASS::*METHOD) (T1);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method, 
			T1 a1) : AsynchronousMethodBase(queue), _instance(instance), _method(method),
			_a1(a1) { _enqueue(); }

	public:
		void execute() const { (_instance->*_method)(_a1); delete this; }

	private:
		CLASS *_instance;
		METHOD _method;		
		T1 _a1;
	};

	//AsynchronousMethod: void + 0 argument
	template<class CLASS>
	class AsynchronousMethod<CLASS, void> : AsynchronousMethodBase
	{
		typedef void (CLASS::*METHOD) (void);

	public:
		AsynchronousMethod(AsynchronousMethodQueue *queue, CLASS *instance, METHOD method) : AsynchronousMethodBase(queue), _instance(instance), _method(method) 
		{ _enqueue(); }

	public:
		void execute() const { (_instance->*_method)(); delete this; }

	private:
		CLASS *_instance;
		METHOD _method;		
	};

	//AsynchronousMethodInvoker
	template <class CLASS>
	class AsynchronousMethodInvoker
	{
	public:
		AsynchronousMethodInvoker(AsynchronousMethodQueue *queue, CLASS *instance) : _queue(queue), _instance(instance), _thread_id(QThread::currentThreadId())
		{		
		}

	public:
		//return + 6 arguments
		template<typename TR, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
		TR invoke(TR (CLASS::*method) (T1, T2, T3, T4, T5, T6), T1 a1, T2 a2, T3 a3, T4 a4, T5 a5, T6 a6)
		{
			if (QThread::currentThreadId() == _thread_id)
				return (_instance->*method)(a1, a2, a3, a4, a5, a6);
			AsynchronousMethod<CLASS, TR, T1, T2, T3, T4, T5, T6> am(_queue, _instance, method, a1, a2, a3, a4, a5, a6);
			return am.get();
		}
		//return + 5 arguments
		template<typename TR, typename T1, typename T2, typename T3, typename T4, typename T5>
		TR invoke(TR (CLASS::*method) (T1, T2, T3, T4, T5), T1 a1, T2 a2, T3 a3, T4 a4, T5 a5)
		{
			if (QThread::currentThreadId() == _thread_id)
				return (_instance->*method)(a1, a2, a3, a4, a5);
			AsynchronousMethod<CLASS, TR, T1, T2, T3, T4, T5> am(_queue, _instance, method, a1, a2, a3, a4, a5);
			return am.get();
		}
		//return + 4 arguments
		template<typename TR, typename T1, typename T2, typename T3, typename T4>
		TR invoke(TR (CLASS::*method) (T1, T2, T3, T4), T1 a1, T2 a2, T3 a3, T4 a4)
		{
			if (QThread::currentThreadId() == _thread_id)
				return (_instance->*method)(a1, a2, a3, a4);
			AsynchronousMethod<CLASS, TR, T1, T2, T3, T4> am(_queue, _instance, method, a1, a2, a3, a4);
			return am.get();
		}
		//return + 3 arguments
		template<typename TR, typename T1, typename T2, typename T3>
		TR invoke(TR (CLASS::*method) (T1, T2, T3), T1 a1, T2 a2, T3 a3)
		{
			if (QThread::currentThreadId() == _thread_id)
				return (_instance->*method)(a1, a2, a3);
			AsynchronousMethod<CLASS, TR, T1, T2, T3> am(_queue, _instance, method, a1, a2, a3);
			return am.get();
		}
		//return + 2 arguments
		template<typename TR, typename T1, typename T2>
		TR invoke(TR (CLASS::*method) (T1, T2), T1 a1, T2 a2)
		{
			if (QThread::currentThreadId() == _thread_id)
				return (_instance->*method)(a1, a2);
			AsynchronousMethod<CLASS, TR, T1, T2> am(_queue, _instance, method, a1, a2);
			return am.get();
		}
		//return + 1 argument
		template<typename TR, typename T1>
		TR invoke(TR (CLASS::*method) (T1), T1 a1)
		{
			if (QThread::currentThreadId() == _thread_id)
				return (_instance->*method)(a1);
			AsynchronousMethod<CLASS, TR, T1> am(_queue, _instance, method, a1);
			return am.get();
		}
		//return + 0 argument
		template<typename TR>
		TR invoke(TR (CLASS::*method) (void))
		{
			if (QThread::currentThreadId() == _thread_id)
				return (_instance->*method)();
			AsynchronousMethod<CLASS, TR> am(_queue, _instance, method);
			return am.get();
		}
		//void + 6 arguments
		template<typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
		void invoke(void (CLASS::*method) (T1, T2, T3, T4, T5), T1 a1, T2 a2, T3 a3, T4 a4, T5 a5, T6 a6)
		{
			if (QThread::currentThreadId() == _thread_id) {
				(_instance->*method)(a1, a2, a3, a4, a5, a6);
				return;
			}
			new AsynchronousMethod<CLASS, void, T1, T2, T3, T4, T5, T6>(_queue, _instance, method, a1, a2, a3, a4, a5, a6);
		}
		//void + 5 arguments
		template<typename T1, typename T2, typename T3, typename T4, typename T5>
		void invoke(void (CLASS::*method) (T1, T2, T3, T4, T5), T1 a1, T2 a2, T3 a3, T4 a4, T5 a5)
		{
			if (QThread::currentThreadId() == _thread_id) {
				(_instance->*method)(a1, a2, a3, a4, a5);
				return;
			}
			new AsynchronousMethod<CLASS, void, T1, T2, T3, T4, T5>(_queue, _instance, method, a1, a2, a3, a4, a5);
		}
		//void + 4 arguments
		template<typename T1, typename T2, typename T3, typename T4>
		void invoke(void (CLASS::*method) (T1, T2, T3, T4), T1 a1, T2 a2, T3 a3, T4 a4)
		{
			if (QThread::currentThreadId() == _thread_id) {
				(_instance->*method)(a1, a2, a3, a4);
				return;
			}
			new AsynchronousMethod<CLASS, void, T1, T2, T3, T4>(_queue, _instance, method, a1, a2, a3, a4);
		}
		//void + 3 arguments
		template<typename T1, typename T2, typename T3>
		void invoke(void (CLASS::*method) (T1, T2, T3), T1 a1, T2 a2, T3 a3)
		{
			if (QThread::currentThreadId() == _thread_id) {
				(_instance->*method)(a1, a2, a3);
				return;
			}
			new AsynchronousMethod<CLASS, void, T1, T2, T3>(_queue, _instance, method, a1, a2, a3);
		}
		//void + 2 arguments
		template<typename T1, typename T2>
		void invoke(void (CLASS::*method) (T1, T2), T1 a1, T2 a2)
		{
			if (QThread::currentThreadId() == _thread_id) {
				(_instance->*method)(a1, a2);
				return;
			}
			new AsynchronousMethod<CLASS, void, T1, T2>(_queue, _instance, method, a1, a2);
		}
		//void + 1 argument
		template<typename T1>
		void invoke(void (CLASS::*method) (T1), T1 a1)
		{
			if (QThread::currentThreadId() == _thread_id) {
				(_instance->*method)(a1);
				return;
			}
			new AsynchronousMethod<CLASS, void, T1>(_queue, _instance, method, a1);
		}
		//void + 0 argument
		void invoke(void (CLASS::*method) (void))
		{
			if (QThread::currentThreadId() == _thread_id) {
				(_instance->*method)();
				return;
			}
			new AsynchronousMethod<CLASS, void>(_queue, _instance, method);
		}

	private:
		AsynchronousMethodQueue *_queue;
		CLASS *_instance;
		Qt::HANDLE _thread_id;
	};

}

#endif //CYMO_ASYNCHRONOUS_METHOD_H