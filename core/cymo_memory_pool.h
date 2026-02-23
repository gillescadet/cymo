//Gilles Cadet (October 2009)

#ifndef CYMO_MEMORY_POOL_H
#define CYMO_MEMORY_POOL_H

#include "cymo_core.h"

#include "cymo_memory_allocator.h"

#include <QHash>
#include <QMutex>
#include <QTime>

namespace CYMO
{
	
	class MemoryPoolSlot;

	//MemoryPool
	class MemoryPool : public MemoryAllocator
	{
	public:
		void initialise(int slot_bit_count);

	public: //overriden from MemoryAllocator
		void *alloc(int size);
		int allocated_size() const;
		void free(void *data, int size);
		void clear();				
		int garbage(int min_size);
		int usefull_size() const;

	private:
		MemoryPool(const QString &type, const QString &name);
		virtual ~MemoryPool();

	private:
		QString _byte2string(int byte);
		void _log_stats(QList<MemoryPoolSlot *> &all_slots);

	private:
		QMutex _mutex;
		QTime time;
		int _last_garbage;
		int _slot_size;
		int _slot_bit_count;
		int _slot_mask;
		QHash<int, MemoryPoolSlot *> _slots;
		int _allocated_size;
		int _usefull_size;
		int _malloc_count;
		int _free_count;

		friend class MemoryManager;
	};

}

#endif //CYMO_MEMORY_POOL_H
