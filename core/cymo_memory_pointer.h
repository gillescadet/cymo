//Gilles Cadet (October 2009)

#ifndef CYMO_MEMORY_POINTER_H
#define CYMO_MEMORY_POINTER_H

#include "cymo_core.h"

namespace CYMO
{

	//MemoryPointer
	template <typename T>
	struct MemoryPointer
	{
	public:
		MemoryPointer() : _data(NULL) {}
		MemoryPointer(MemoryAllocator *ma, int count) : _ma(ma), _size(count * sizeof(T))
		{
			_data = _ma->alloc(_size);
		}
		~MemoryPointer()
		{ 
			clear();
		}

	public:
		void clear() 
		{
			if (_data)
				_ma->free(_data, _size);
			_data = NULL;
		}

	public:
		operator bool () const { return _data != NULL; }
		bool operator! () const { return !_data; }
		T & operator* () const { return *_data; }
		T * operator-> () const { return _data; }		
		bool operator== ( const MemoryPointer<T> &other ) { return other._data == _data; }

	private:
		MemoryPointer(const MemoryPointer<T> &other) 
		{
			_ma = other.ma;
			_data = other.data;
			_size = other.size;
			other._data = NULL;
		}

	private:
		MemoryPointer<T> & operator= (const MemoryPointer<T> &other) 
		{			
			if (_data != other._data) {
				clear();
				_ma = other.ma;
				_data = other.data;
				_size = other.size;
				other._data = NULL;
			}
			return this;
		}

	private:
		MemoryAllocator *_ma;
		int _size;
		T *_data;
	};

}

#endif //CYMO_MEMORY_POINTER_H