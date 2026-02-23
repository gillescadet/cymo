//Gilles Cadet (November 2009)

#ifndef CYMO_AUDIO_FORMAT_H
#define CYMO_AUDIO_FORMAT_H

#include "cymo_core.h"

#include <memory.h>

namespace CYMO
{

	//AudioFormat
	class CYMO_CORE_API AudioFormat
	{
	public:
		AudioFormat() : _rate(0), _channel_count(0), _sample_size(0) {}
		AudioFormat(int rate, int channel_count, int sample_size) : _rate(rate), _channel_count(channel_count), _sample_size(sample_size) {}

	public:				
		int channel_count() const { return _channel_count; }
		bool is_null() const { return !_rate; }
		int rate() const { return _rate; }
		int sample_size() const { return _sample_size; }

	public:
		bool operator == (const AudioFormat &other) const 
		{
			return memcmp(this, &other, sizeof(AudioFormat)) == 0;
		}

	private:
		int _channel_count;
		int _rate;		
		int _sample_size;
	};

};

#endif //CYMO_AUDIO_FORMAT_H