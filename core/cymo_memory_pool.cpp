//Gilles Cadet (October 2009)

#include "cymo_memory_pool.h"

#include <QtDebug>
#include <QMutexLocker>
#include <QList>
#include <QStack>
#include <QVector>

//#define DEBUG_CYMO_MEMORY_POOL

#define CYMO_MEMORY_POOL_GARBAGE_TIME			5000
#define CYMO_MEMORY_POOL_GARBAGE_DEFAULTSIZE	0
#define CYMO_MEMORY_POOL_GARBAGE_RATIO			1.25
#define CYMO_MEMORY_POOL_GARBAGE_MINSIZE		(256 * 1024) //256 kio

namespace CYMO
{

	//MemoryPoolSlot
	class MemoryPoolSlot
	{

	public:

		MemoryPoolSlot(int aunit_size, int *malloc_count, int *free_count) : 
		  unit_size(aunit_size), 
			  _malloc_count(*malloc_count),
			  _free_count(*free_count),
			  allocated_size(0),
			  usefull_size(0)
		  {
		  }

		  ~MemoryPoolSlot()
		  {
			  clear();
		  }

		  void clear()
		  {
			  for (int i = 0; i < _alloc_data.size(); i++) {
				  free(_alloc_data[i]);
				  _free_count++;
			  }
			  _alloc_data.clear();
			  _free_data.clear();
			  allocated_size = 0;
			  usefull_size = 0;
		  }

		  void *pop_free_data(int size)
		  {
			  if (_free_data.isEmpty()) 
				  return NULL;
			  usefull_size += size;
			  return _free_data.pop();
		  }

		  void push_free_data(void *data, int size)
		  {
			  usefull_size -= size;
			  _free_data.push(data);
		  }

		  void *alloc(int size)
		  {
			  void *data = malloc(unit_size);
			  _malloc_count++;
			  _alloc_data.append(data);
			  allocated_size += unit_size;		
			  usefull_size += size;
			  return data;
		  }

		  int garbage()
		  {			
			  QVector<void *> temp_alloc_data(_alloc_data);
			  _alloc_data.clear();
			  qSort(temp_alloc_data);
			  qSort(_free_data);
#if 0
			  qDebug() << "GARBAGE BEGIN";
			  
			  qDebug() << "ALLOC BEFORE";
			  for (int i = 0; i < temp_alloc_data.size(); i++)
				  qDebug() << qNum((int)temp_alloc_data[i]);

			  qDebug() << "FREE";
			  for (QStack<void *>::iterator it = _free_data.begin(); it != _free_data.end(); it++)
				  qDebug() << qNum((int)*it);
#endif
			  const int max_alloc_index = temp_alloc_data.size();
			  int cur_alloc_index = 0;
			  int deleted_size = 0;			  
			  for (QStack<void *>::iterator it = _free_data.begin(); it != _free_data.end(); it++) { //delete all free data and compact alloc data
				  void *data = *it;
				  while (cur_alloc_index < max_alloc_index) {
					  if (temp_alloc_data[cur_alloc_index] < data)
						_alloc_data.append(temp_alloc_data[cur_alloc_index++]);
					  else if (temp_alloc_data[cur_alloc_index] == data) {
						  cur_alloc_index++;
						  break;
					  }
				  }
				  free(data);
				  _free_count++;
				  deleted_size += unit_size; 
			  }
			  while (cur_alloc_index < max_alloc_index) //add remaining data
				  _alloc_data.append(temp_alloc_data[cur_alloc_index++]);
			  _free_data.clear();
			  _free_data.squeeze();
			  if (_alloc_data.size() < 10)
				  _alloc_data.squeeze();
			  allocated_size -= deleted_size;
#if 0
			  qDebug() << "ALLOC AFTER";
			  for (int i = 0; i < _alloc_data.size(); i++)
				  qDebug() << qNum((int)_alloc_data[i]);

			  qDebug() << "GARBAGE END";
#endif
			  return deleted_size;
		  }

	public:
		const int unit_size;
		int allocated_size;
		int usefull_size;		

	private:
		int &_malloc_count;
		int &_free_count;
		QVector<void *> _alloc_data;
		QStack<void *> _free_data;		

	};

}

using namespace CYMO;

//MemoryPool

MemoryPool::MemoryPool(const QString &type, const QString &name) : MemoryAllocator(type, name),
_malloc_count(0),
_free_count(0)
{
	initialise(12); //page de 4 kio
}

MemoryPool::~MemoryPool()
{
	clear();
	Q_ASSERT_X(_malloc_count == _free_count, "MemoryPool::~MemoryPool", "Memory leak");
}

void MemoryPool::initialise(int slot_bit_count)
{
	clear();
	QMutexLocker l(&_mutex);
	_slot_size = 1 << slot_bit_count;
	_slot_bit_count = slot_bit_count;
	_slot_mask = (1 << slot_bit_count) - 1;
	time.start();
}

void *MemoryPool::alloc(int size)
{
	if (!size)
		return NULL;
	const int cur_time = time.elapsed();
	if (cur_time - _last_garbage > CYMO_MEMORY_POOL_GARBAGE_TIME)
		garbage(CYMO_MEMORY_POOL_GARBAGE_DEFAULTSIZE);
	QMutexLocker l(&_mutex);
	const int key = (size + _slot_mask) >> _slot_bit_count;
	QHash<int, MemoryPoolSlot *>::iterator it = _slots.find(key);
	MemoryPoolSlot *slot;
	if (it != _slots.end()) { //get existing slot
		slot = it.value();
		void *data = slot->pop_free_data(size);
		if (data) { //check free data
			_usefull_size += size;
			return data;
		}
	}
	else { //create a new slot
		slot = new MemoryPoolSlot(key << _slot_bit_count, &_malloc_count, &_free_count);
		_slots.insert(key, slot);
	}
	//allocate data	
	void *data = slot->alloc(size);
	_allocated_size += slot->unit_size;		
	_usefull_size += size;
	return data;
}

void MemoryPool::free(void *data, int size)
{
	if (!size)
		return;
	QMutexLocker l(&_mutex);
	const int key = (size + _slot_mask) >> _slot_bit_count;
	MemoryPoolSlot *slot = _slots[key];
	Q_ASSERT_X(slot, "MemoryPool::free", "no slot found");
#if 0 //usefull but very expensive control
	Q_ASSERT_X(slot->_alloc_data.indexOf(data) >= 0, "MemoryPool::free", "no data found in slot");
#endif
	//add data in the slot
	slot->push_free_data(data, size);
	_usefull_size -= size;
}

void MemoryPool::clear()
{
	QMutexLocker l(&_mutex);
	qDeleteAll(_slots.values());
	_slots.clear();
	_allocated_size = 0;
	_usefull_size = 0;
	_last_garbage = time.elapsed();
}

QString MemoryPool::_byte2string(int byte)
{
	if (byte >= 10 * 1024 * 1024)
		return QString().number((float)byte / (1024 * 1024), 'f', 1) + " Mio";
	if (byte >= 10 * 1024)
		return QString().number((float)byte / 1024, 'f', 1) + " Kio";
	return qNum(byte) + " o";
}

void MemoryPool::_log_stats(QList<MemoryPoolSlot *> &all_slots)
{
	qDebug() << "[MemoryPool::_log_stats] malloc_count " + qNum(_malloc_count) + ", _free_count " + qNum(_free_count);
	qDebug() << "[MemoryPool::_log_stats] allocated " + _byte2string(_allocated_size) + ", usefull " + _byte2string(_usefull_size);
	for (QList<MemoryPoolSlot *>::iterator it = all_slots.begin(); it != all_slots.end(); it++) {
		MemoryPoolSlot *slot = *it;
		qDebug() << "[MemoryPool::_log_stats] slot # " + _byte2string(slot->unit_size) + 
			", allocated " + _byte2string(slot->allocated_size) +
			", usefull " + _byte2string(slot->usefull_size);
	}	
}

int MemoryPool::garbage(int min_size)
{
	const int cur_time = time.elapsed();	
	if (cur_time  - _last_garbage < 500) //ignore frequent usage
		return 0;
	QMutexLocker l(&_mutex);
	int deleted_size = 0;
	QList<MemoryPoolSlot *> all_slots = _slots.values();
#ifdef DEBUG_CYMO_MEMORY_POOL
	qDebug() << "[MemoryPool::garbage] *** CHECK ***";
	_log_stats(all_slots);
#endif
	bool garbaged = false;
	for (QList<MemoryPoolSlot *>::iterator it = all_slots.begin(); it != all_slots.end(); it++) {
		MemoryPoolSlot *slot = *it;
		if (slot->allocated_size > CYMO_MEMORY_POOL_GARBAGE_MINSIZE && 
			slot->usefull_size * CYMO_MEMORY_POOL_GARBAGE_RATIO) {
			garbaged = true;
			deleted_size += slot->garbage();
			if (min_size && deleted_size >= min_size) //enough place now
				break;
		}
	}		
	if (garbaged) {
		_allocated_size -= deleted_size;	
#ifdef DEBUG_CYMO_MEMORY_POOL
		qDebug() << "[MemoryPool::garbage] *** GARBAGE " + _byte2string(deleted_size) + " ***";
		_log_stats(all_slots);
#endif
	}
	_last_garbage = cur_time;		
	return deleted_size;
}

int MemoryPool::allocated_size() const
{
	return _allocated_size;
}

int MemoryPool::usefull_size() const
{
	return _usefull_size;
}