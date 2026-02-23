//Gilles Cadet (October 2009)

#ifndef CYMO_MEMORY_ALLOCATOR_H
#define CYMO_MEMORY_ALLOCATOR_H

#include "cymo_core.h"

#include <QString>

namespace CYMO
{

	//MemoryAllocator
	class MemoryAllocator
	{
	public:
		const QString &name() const { return _name; }
		const QString &type_name() const { return _type; }

	public:		
		virtual void *alloc(int size) = 0;
		template <typename T>
		void alloc(T** ppobject, int count) {
			*ppobject = reinterpret_cast<T *>(alloc(count * sizeof(T)));
		}
		virtual int allocated_size() const = 0;
		virtual void clear() = 0;
		virtual void free(void *data, int size) = 0;		
		virtual int garbage(int min_size) = 0;		
		virtual int usefull_size() const = 0;

	protected:
		MemoryAllocator(const QString &type, const QString &name) : _type(type), _name(name) {}
		virtual ~MemoryAllocator() {}

	private:
		QString _type;
		QString _name;

		friend class MemoryManager;
	};

}

#endif //CYMO_MEMORY_ALLOCATOR_H