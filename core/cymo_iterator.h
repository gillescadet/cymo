//Gilles Cadet (April 2010)

#ifndef CYMO_ITERATOR_H
#define CYMO_ITERATOR_H

#include "cymo_core.h"

namespace CYMO
{

	//GenericIterator
	template <class CONTAINER_ITERATOR>
	class GenericIterator
	{
	public:
		GenericIterator() {}

	public:
		bool has_next() const
		{ 
			return _it != _end; 
		}

	protected:
		void init(CONTAINER_ITERATOR begin, CONTAINER_ITERATOR end)
		{
			_it = begin;
			_end = end;
		}		
		template <typename CONTAINER_TYPE_VALUE>
		CONTAINER_TYPE_VALUE next()
		{
			return *(_it++);
		}

	private:
		CONTAINER_ITERATOR _it;
		CONTAINER_ITERATOR _end;
	};

}

#endif //CYMO_ITERATOR_H