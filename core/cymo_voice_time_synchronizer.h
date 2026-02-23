//Gilles Cadet (November 2009)

#ifndef CYMO_TIME_SYNCHRONIZER
#define CYMO_TIME_SYNCHRONIZER

#include "cymo_core.h"

namespace CYMO
{
	
	//VoiceTimeSynchronizer
	class CYMO_CORE_API VoiceTimeSynchronizer
	{
	public:
		const static int SIZE_BIT_COUNT = 8;
		const static int SIZE = 1 << SIZE_BIT_COUNT;
		const static int SIZE_MASK = SIZE - 1;

	public:
		VoiceTimeSynchronizer();
		virtual ~VoiceTimeSynchronizer();

	public:	
		int get_espected_reception_time(int incoming_time) const;
		void reset();
		void synchronize(int reception_time, int incoming_time);			
		int time_offset() const { return _min_time_offset; }

	private:	
		int _time_offsets[SIZE];
		int _pos;
		int _min_time_offset;
	};

}

#endif //CYMO_TIME_SYNCHRONIZER