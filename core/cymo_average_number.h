//Gilles Cadet (November 2009)

#ifndef CYMO_AVERAGE_NUMBER_H
#define CYMO_AVERAGE_NUMBER_H

#include "cymo_core.h"

namespace CYMO
{

	//AverageNumber
	template <typename TYPE_VALUE, typename TYPE_AVERAGE = TYPE_VALUE, int FREQUENCY = 50>
	class AverageNumber
	{
	public:
		static const int frequency = FREQUENCY;

	public:
		AverageNumber()
		{
			reset();
		}

	public:
		void add(TYPE_VALUE value) {
			_cumuled_value += value;
			_cumul_count++;
			if (_cumul_count == FREQUENCY) {
				_average_value = (TYPE_AVERAGE)_cumuled_value / FREQUENCY;
				_cumuled_value = 0;
				_cumul_count = 0;
				_updated = true;
			}
		}
		bool is_updated()
		{
			return _updated;
		}
		TYPE_AVERAGE average()
		{
			_updated = false;
			return _average_value;
		}
		void reset()
		{
			_cumuled_value = 0;
			_average_value = 0;
			_cumul_count = 0;			
			_updated = false;
		}

	private:	
		TYPE_VALUE _cumuled_value;	
		TYPE_AVERAGE _average_value;	
		int _cumul_count;
		bool _updated;	
	};

	//AverageNumber
	template <typename TYPE_VALUE, typename TYPE_AVERAGE = TYPE_VALUE, int VALUE_DURATION = 1000>
	class AverageNumberOverTime
	{
	public:
		static const int DURATION = VALUE_DURATION;

	public:
		AverageNumberOverTime()
		{
			reset();
		}

	public:
		void add(TYPE_VALUE value, int sys_time) {
			_cumuled_value += value;
			const int delay = _start_time < 0 ? DURATION : sys_time - _start_time;
			if (delay >= DURATION) {
				_average_value = (TYPE_AVERAGE)_cumuled_value * 1000 / delay;
				_cumuled_value = 0;
				_start_time = sys_time;
				_updated = true;
			}
		}
		bool is_updated()
		{
			return _updated;
		}
		TYPE_AVERAGE average()
		{			
			_updated = false;
			return _average_value;
		}
		void reset()
		{
			_start_time = -1;
			_average_value = 0;
			_cumuled_value = 0;			
			_updated = false;
		}

	private:	
		int _start_time;
		TYPE_VALUE _cumuled_value;	
		TYPE_AVERAGE _average_value;	
		bool _updated;	
	};

}

#endif //CYMO_AVERAGE_NUMBER_H