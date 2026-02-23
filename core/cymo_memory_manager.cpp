//Gilles Cadet (October 2009)

#include "cymo_memory_manager.h"
#include "cymo_memory_pool.h"

#include <QMutexLocker>

//Gilles Cadet (October 2009)
//TODO: must check if all singletons and managers are protected against concurrent access
//see ticket #20

using namespace CYMO;

template<>
MemoryManager *Singleton<MemoryManager>::_instance = NULL;

MemoryManager::MemoryManager()
{
}

MemoryManager::~MemoryManager()
{
	for (int i = 0; i < _allocators.size(); i++)
		delete _allocators[i];
}

MemoryAllocator *MemoryManager::create_memory_allocator(const QString &type, const QString &name)
{	
	QMutexLocker l(&_mutex);
	MemoryAllocator *ma = NULL;
	if (type == "POOL")
		ma = new MemoryPool(type, name);
	if (ma) {
		_allocators.append(ma);
		return ma;
	}
	return NULL;
}

void MemoryManager::destroy_memory_allocator(MemoryAllocator *ma)
{
	QMutexLocker l(&_mutex);
	const int id = _allocators.indexOf(ma);
	if (id >= 0) {
		_allocators.remove(id);
		delete ma;
	}
}

int MemoryManager::global_allocated_size() const
{
	QMutexLocker l(&_mutex);
	int global_allocated_size = 0;
	for (int i = 0; i < _allocators.size(); i++)
		global_allocated_size += _allocators[i]->allocated_size();
	return global_allocated_size;
}

int MemoryManager::global_usefull_size() const
{
	QMutexLocker l(&_mutex);
	int global_usefull_size = 0;
	for (int i = 0; i < _allocators.size(); i++)
		global_usefull_size += _allocators[i]->usefull_size();
	return global_usefull_size;
}