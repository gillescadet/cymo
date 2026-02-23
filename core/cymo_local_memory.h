//Gilles Cadet (November 2009)

#ifndef CYMO_LOCAL_MEMORY_H
#define CYMO_LOCAL_MEMORY_H

#include "cymo_core.h"

#ifndef Q_WS_WIN

#include <alloca.h>

#endif

namespace CYMO
{

	//TemporaryMemory
	template<typename T>
	class LocalMemory
	{
	public:
		LocalMemory(int type_count) : 
			_type_count(type_count), 
#if 1
			_need_allocation(type_count * sizeof(T) >= 256 * 1024) //256Kio limit between alloca and new
#else
			_need_allocation(true) //force memory allocation
#endif
		{
			if (_need_allocation)
				_data = new T[type_count];
			else
				_data = (T *)alloca(type_count * sizeof(T));
		}
		~LocalMemory() 
		{
			if (_need_allocation) 
				delete [] _data;
		}

	public:
		T *data() { return _data; }

	public:
		operator T* () { return _data; }
		operator const T* () const { return _data; }

	private:
		const bool _need_allocation;
		const int _type_count;
		T *_data;
	};

}

#endif //CYMO_LOCAL_MEMORY_H