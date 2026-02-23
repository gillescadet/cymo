//Gilles Cadet (November 2009)

#include "cymo_voice_jitter_filter.h"

#include <math.h>
#include <stdlib.h>

using namespace CYMO;

//VoiceJitterFilter

VoiceJitterFilter::VoiceJitterFilter()
{
}

VoiceJitterFilter::~VoiceJitterFilter()
{
}

void VoiceJitterFilter::reset(int default_value)
{
	_pos = 0;
	_sum_x = 0;
	_sum_x2 = 0;
	_ave = default_value;
	_threasold = _ave;
	for (int i = 0; i < SIZE; i++) {
		_jitters[i] = _ave;
		_sum_x += _ave;
		_sum_x2 += _ave * _ave;
	}	
}

void VoiceJitterFilter::update(int jitter)
{
	//upodate jitter threasold
	const int jitter_to_add = __min(jitter, __min(20 + 2 * _ave, 250)); //prevent from spike
	const int jitter_to_remove = _jitters[_pos & SIZE_MASK];
	_jitters[_pos & SIZE_MASK] = jitter_to_add;				
	_pos++;
	_sum_x += jitter_to_add - jitter_to_remove;
	_sum_x2 += jitter_to_add * jitter_to_add - jitter_to_remove * jitter_to_remove;
	_ave = _sum_x >> SIZE_BIT_COUNT;
	const int ave2 = _sum_x2 >> SIZE_BIT_COUNT;
	const int variance = ave2 - _ave * _ave;
	_threasold = _ave + 3 * sqrtl(variance);
}