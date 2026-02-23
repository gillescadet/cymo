//Gilles Cadet (October 2009)

#ifndef CYMO_MEMORY_MANAGER
#define CYMO_MEMORY_MANAGER

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QMutex>
#include <QVector>

namespace CYMO
{

	class MemoryAllocator;

	//MemoryManager
	class MemoryManager : public Singleton<MemoryManager>
	{
	public:
		MemoryAllocator *create_memory_allocator(const QString &type, const QString &name);
		void destroy_memory_allocator(MemoryAllocator *ma);		
		int global_allocated_size() const;
		int global_usefull_size() const;

	private:
		MemoryManager();
		virtual ~MemoryManager();

	private:
		mutable QMutex _mutex;
		QVector<MemoryAllocator *> _allocators;

		friend class Singleton<MemoryManager>;
	};

}

#endif //CYMO_MEMORY_MANAGER