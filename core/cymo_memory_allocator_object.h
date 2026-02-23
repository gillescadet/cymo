//Gilles Cadet (November 2009)

#ifndef CYMO_MEMORY_ALLOCATOR_OBJECT_H
#define CYMO_MEMORY_ALLOCATOR_OBJECT_H

#include "cymo_core.h"
#include "cymo_memory_allocator.h"

namespace CYMO
{

	//MemoryAllocatorObject

	template<class OBJECT>
	class MemoryAllocatorObject
	{
	public:
		void *operator new (size_t s) 
		{ 
			Q_ASSERT_X(false, "MemoryAllocatorObject::new", "not allowed");
			return NULL;
		} 
		void *operator new [] (size_t s) 
		{ 
			Q_ASSERT_X(false, "MemoryAllocatorObject::new", "not allowed");
			return NULL;
		} 
		void *operator new (size_t s, MemoryAllocator *ma) 
		{ 			
			Q_ASSERT_X(sizeof(OBJECT) == s, "MemoryAllocatorObject::new", "bad size");
			void *mao = ma->alloc(sizeof(OBJECT)); 
			reinterpret_cast<MemoryAllocatorObject *>(mao)->_ma = ma;
			return mao;
		} 
		void *operator new [] (size_t s, MemoryAllocator *ma) 
		{ 
			Q_ASSERT_X(sizeof(OBJECT) == s, "MemoryAllocatorObject::new", "bad size");
			void *mao = ma->alloc(sizeof(OBJECT)); 
			reinterpret_cast<MemoryAllocatorObject *>(mao)->_ma = ma;
			return mao;
		} 
		void operator delete (void *p) 
		{ 
			reinterpret_cast<MemoryAllocatorObject *>(p)->_ma->free(p, sizeof(OBJECT));
		}
		void operator delete [] (void *p) 
		{ 
			reinterpret_cast<MemoryAllocatorObject *>(p)->_ma->free(p, sizeof(OBJECT));
		}
		void operator delete (void *p, MemoryAllocator *ma) //called when an exception occured during new
		{ 
			ma->free(p, sizeof(OBJECT));
		} 
		void operator delete [] (void *p, MemoryAllocator *ma) //called when an exception occured during new
		{ 
			ma->free(p, sizeof(OBJECT));
		} 
	private:
		MemoryAllocator *_ma;
	};

}

#endif //CYMO_MEMORY_ALLOCATOR_OBJECT_H