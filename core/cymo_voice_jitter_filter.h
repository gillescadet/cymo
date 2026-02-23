//Gilles Cadet (November 2009)

#ifndef CYMO_VOICE_JITTER_FILTER_H
#define CYMO_VOICE_JITTER_FILTER_H

#include "cymo_core.h"

namespace CYMO
{

	//VoiceJitterFilter
	class CYMO_CORE_API VoiceJitterFilter
	{
	public:
		const static int SIZE_BIT_COUNT = 8;
		const static int SIZE = 1 << SIZE_BIT_COUNT;
		const static int SIZE_MASK = SIZE - 1;

	public:
		VoiceJitterFilter();
		virtual ~VoiceJitterFilter();

	public:
		void reset(int default_value);
		void update(int jitter);
		int threasold() const { return _threasold; }

	private:	
		int _jitters[SIZE];		
		int _pos;
		int _sum_x;
		int _sum_x2;
		int _ave;
		int _threasold;	
	};

}

#endif //CYMO_VOICE_JITTER_FILTER_H