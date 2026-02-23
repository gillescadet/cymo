//Gilles Cadet (August 2009)

#ifndef CYMO_SINGLETON_H
#define CYMO_SINGLETON_H

#include "cymo_core.h"

namespace CYMO
{

	//Gilles Cadet (August 2009)
	//TODO: implement all singleton classes with this template
	
	//SingletonBase
	class CYMO_CORE_API SingletonBase
	{
	public:
		SingletonBase();
		virtual ~SingletonBase();

	protected:
		void add_to_global_amanager();
	};

#if defined(Q_CC_MSVC)
#pragma warning(pop)
//warning C4661: 'CYMO::SingletonBase *CYMO::Singleton<CLASS>::_instance' : no suitable definition provided for explicit template instantiation request
#pragma warning(disable: 4661)
#endif

	//Singleton
	template <class CLASS>
	class Singleton : protected SingletonBase
	{
	public:
		static CLASS *create() {
			Q_ASSERT_X(!_instance, "Singleton::create", "singleton already created");
			return instance();
		}
		static CLASS *instance() {
			if (!_instance) {
				_instance = new CLASS();
				_instance->add_to_global_amanager();
			}
			return reinterpret_cast<CLASS *>(_instance);
		}
		static bool is_created() { return _instance != NULL; }

	protected:
		static CLASS *_instance;
	};

#if defined(Q_CC_MSVC)
#pragma warning(push)
#endif

}

#endif //CYMO_SINGLETON_H
