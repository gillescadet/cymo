//Gilles Cadet (August 2009)

#include "cymo_singleton.h"

#include "cymo_system.h"

#include <QStack>

namespace CYMO
{

	//SingletonManager
	class SingletonManager
	{
	public:
		SingletonManager() : _deletion(false) {}
		~SingletonManager() 
		{
			_deletion = true;
			while (!_singletons.isEmpty())
				delete _singletons.pop();
		}

	public:
		void add_singleton(SingletonBase *singleton) 
		{			
			_singletons.push(singleton);
		}

		void remove_singleton(SingletonBase *singleton) 
		{
			if (_deletion) return;
			int id = _singletons.indexOf(singleton);
			if (id >= 0) 
				_singletons.remove(id);
		}

	private:
		QStack<SingletonBase *> _singletons;
		bool _deletion;
	};

	SingletonManager global_single_manager;

}

using namespace CYMO;

//SingletonBase

//Gilles Cadet (August 2009)
//TODO: replace all assertions with Q_ASSERT_X macro (defined in QtGlobal.h wich is included in cymo_core.h)

SingletonBase::SingletonBase()
{
	//Q_ASSERT_X(!_instance, "SingletonBase::SingletonBase", "Singleton object already created");
	//_instance = this;
	//global_single_manager.add_singleton(this);
}

void SingletonBase::add_to_global_amanager()
{
	global_single_manager.add_singleton(this);
}

SingletonBase::~SingletonBase() 
{
	//Q_ASSERT_X(_instance, "SingletonBase::SingletonBase", "Singleton object not exist");
	//_instance = NULL;
	global_single_manager.remove_singleton(this);
}