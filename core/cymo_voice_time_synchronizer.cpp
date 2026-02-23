#include "cymo_voice_time_synchronizer.h"

#include "limits.h"

using namespace CYMO;

//VoiceTimeSynchronizer

VoiceTimeSynchronizer::VoiceTimeSynchronizer()
{
}

VoiceTimeSynchronizer::~VoiceTimeSynchronizer()
{
}

void VoiceTimeSynchronizer::synchronize(int reception_time, int incoming_time)
{
	//update time offset
	const int incoming_time_offset = reception_time - incoming_time;	
	const int previous_time_offset = _time_offsets[_pos & SIZE_MASK];
	_time_offsets[_pos & SIZE_MASK] = incoming_time_offset;
	if (incoming_time_offset <= _min_time_offset) //new min
		_min_time_offset = incoming_time_offset;		
	else if (previous_time_offset == _min_time_offset) { //are we removing the current min? -> compute new min
		_min_time_offset = INT_MAX;
		for (int i = 0; i < SIZE; i++) {
			if (_time_offsets[i] < _min_time_offset)
				_min_time_offset = _time_offsets[i];
		}
	}
	_pos++;
}

int VoiceTimeSynchronizer::get_espected_reception_time(int incoming_time) const
{
	return _min_time_offset + incoming_time;
}

void VoiceTimeSynchronizer::reset()
{
	_pos = 0;
	_min_time_offset = INT_MAX;
	for (int i = 0; i < SIZE; i++)
		_time_offsets[i] = INT_MAX;
}
