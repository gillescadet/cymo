//Gilles Cadet (November 2009)

#include "cymo_speex_codec_impl.h"

using namespace CYMO;

//SpeexCoderImpl

SpeexCoderImpl::SpeexCoderImpl() :
_enc_state(NULL)
{
	speex_bits_init(&_bits);
}

bool SpeexCoderImpl::initialise(int sample_rate)
{	
	switch (sample_rate) {
		case 8000: _enc_state = speex_encoder_init(speex_lib_get_mode(SPEEX_MODEID_NB)); break;
		case 16000: _enc_state = speex_encoder_init(speex_lib_get_mode(SPEEX_MODEID_WB)); break;
		case 32000: _enc_state = speex_encoder_init(speex_lib_get_mode(SPEEX_MODEID_UWB)); break;
	}
	if (_enc_state)
		speex_encoder_ctl(_enc_state, SPEEX_GET_FRAME_SIZE, &frame_size);
	return _enc_state != NULL;
}

SpeexCoderImpl::~SpeexCoderImpl()
{
	if (_enc_state)
		speex_encoder_destroy(_enc_state);
	speex_bits_destroy(&_bits);	
}

int SpeexCoderImpl::encode(const short *input_frame)
{
	speex_bits_reset(&_bits);
	if (!speex_encode_int(_enc_state, const_cast<short *>(input_frame), &_bits))
		return 0;
	return speex_bits_nbytes(&_bits);
}

int SpeexCoderImpl::write(char *output_buffer, int output_max_size)
{
	return speex_bits_write(&_bits, output_buffer, output_max_size);
}

void SpeexCoderImpl::set_abr(int bitrate)
{
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_SET_ABR, &bitrate);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::set_abr", "speex error");
}

void SpeexCoderImpl::set_complexity(int complexity)
{
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_SET_COMPLEXITY, &complexity);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::set_complexity", "speex error");
}

void SpeexCoderImpl::set_vad(bool active)
{
	int val = active ? 1 : 0;
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_SET_VAD, &val);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::set_vad", "speex error");
}

void SpeexCoderImpl::set_dtx(bool active)
{
	int val = active ? 1 : 0;
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_SET_DTX, &val);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::set_dtx", "speex error");
}

void SpeexCoderImpl::set_vbr(bool active)
{
	int val = active ? 1 : 0;
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_SET_VBR, &val);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::set_vbr", "speex error");
}

void SpeexCoderImpl::set_vbr_quality(float quality)
{
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_SET_VBR_QUALITY, &quality);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::set_vbr_complexity", "speex error");
}

int SpeexCoderImpl::get_abr()
{
	int val;
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_GET_ABR, &val);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::get_abr", "speex error");
	return val;
}

int SpeexCoderImpl::get_complexity()
{
	int val;
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_GET_COMPLEXITY, &val);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::get_complexity", "speex error");
	return val;
}

bool SpeexCoderImpl::get_vad()
{
	int val;
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_GET_VAD, &val);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::get_vad", "speex error");
	return val == 1;
}

bool SpeexCoderImpl::get_dtx()
{
	int val;
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_GET_DTX, &val);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::get_dtx", "speex error");
	return val == 1;
}

bool SpeexCoderImpl::get_vbr()
{
	int val;
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_GET_VBR, &val);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::get_vbr", "speex error");
	return val == 1;
}

float SpeexCoderImpl::get_vbr_quality()
{
	float val;
	const int ret = speex_encoder_ctl(_enc_state, SPEEX_GET_VBR_QUALITY, &val);
	Q_ASSERT_X(ret == 0, "SpeexCoderImpl::get_vbr_quality", "speex error");
	return val;
}



//SpeexDecoderImpl

SpeexDecoderImpl::SpeexDecoderImpl() : 
_dec_state(NULL)
{
	speex_bits_init(&_bits);
	
}

bool SpeexDecoderImpl::initialise(int sample_rate)
{
	switch (sample_rate) {
		case 8000: _dec_state = speex_decoder_init(speex_lib_get_mode(SPEEX_MODEID_NB)); break;
		case 16000: _dec_state = speex_decoder_init(speex_lib_get_mode(SPEEX_MODEID_WB)); break;
		case 32000: _dec_state = speex_decoder_init(speex_lib_get_mode(SPEEX_MODEID_UWB)); break;
	}
	if (_dec_state)
		speex_decoder_ctl(_dec_state, SPEEX_GET_FRAME_SIZE, &frame_size);	
	return _dec_state != NULL;
}

SpeexDecoderImpl::~SpeexDecoderImpl()
{
	if (_dec_state) 
		speex_decoder_destroy(_dec_state);
	speex_bits_destroy(&_bits);	
}

int SpeexDecoderImpl::decode(const char *input_buffer, int byte_count, short *output_frame)
{
	if (!byte_count) //white frame
		speex_decode_int(_dec_state, 0, output_frame);
	else {
		speex_bits_read_from(&_bits, const_cast<char *>(input_buffer), byte_count);
		speex_decode_int(_dec_state, &_bits, output_frame);
	}
	return frame_size;
}

int SpeexDecoderImpl::get_activity()
{
	int val;
	const int ret = speex_decoder_ctl(_dec_state, SPEEX_GET_ACTIVITY, &val);
	Q_ASSERT_X(ret == 0, "SpeexDecoderImpl::get_activity", "speex error");
	return val;
}

bool SpeexDecoderImpl::get_enhancement()
{
	int val;
	const int ret = speex_decoder_ctl(_dec_state, SPEEX_GET_ENH, &val);
	Q_ASSERT_X(ret == 0, "SpeexDecoderImpl::get_enhancement", "speex error");
	return val == 1;
}

void SpeexDecoderImpl::set_enhancement(bool active)
{
	int val = active ? 1 : 0;
	const int ret = speex_decoder_ctl(_dec_state, SPEEX_SET_ENH, &val);
	Q_ASSERT_X(ret == 0, "SpeexDecoderImpl::set_enhancement", "speex error");
}

//SpeexPreprocessorImpl

SpeexPreprocessorImpl::SpeexPreprocessorImpl() :
_preprocess_state(NULL),
_echo_state(NULL)
{
}

SpeexPreprocessorImpl::~SpeexPreprocessorImpl()
{
	if (_echo_state)
		speex_echo_state_destroy(_echo_state);
	if (_preprocess_state)
		speex_preprocess_state_destroy(_preprocess_state);
}

void SpeexPreprocessorImpl::suppress_echo(const short *captured_buffer, const short *played_buffer, short *filtered_buffer)
{
	speex_echo_cancellation(_echo_state, captured_buffer, played_buffer, filtered_buffer);	
}

int SpeexPreprocessorImpl::preprocess(short *inout_buffer)
{
	return speex_preprocess_run(_preprocess_state, inout_buffer);
}

bool SpeexPreprocessorImpl::initialise(int frame_size, int sample_rate)
{
	_frame_size = frame_size;
	_preprocess_state = speex_preprocess_state_init(frame_size, sample_rate);
	if (!_preprocess_state)
		return false;
	int tail_size = sample_rate * 100 / 1000; //tail duration of 100 ms
	tail_size = ((tail_size + frame_size - 1) / frame_size) * frame_size; //mutiple of frame_size
	_echo_state = speex_echo_state_init(frame_size, tail_size); 
	if (!_echo_state)
		return false;	
	speex_echo_ctl(_echo_state, SPEEX_ECHO_SET_SAMPLING_RATE, &sample_rate);
	return true;
}

void SpeexPreprocessorImpl::set_echo_residual_suppresssion(bool active)
{
	if (active)
		speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_SET_ECHO_STATE, _echo_state);
	else
		speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_SET_ECHO_STATE, NULL);
}

bool SpeexPreprocessorImpl::get_echo_residual_suppresssion()
{
	void *val;
	speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_GET_ECHO_STATE, &val);
	return val != NULL;
}

void SpeexPreprocessorImpl::set_denoise(bool active)
{
	int val = active ? 1 : 0;
	const int ret = speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_SET_DENOISE, &val);
	Q_ASSERT_X(ret == 0, "SpeexPreprocessorImpl::set_denoise", "speex error");
}

void SpeexPreprocessorImpl::set_agc(bool active)
{
	int val = active ? 1 : 0;
	const int ret = speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_SET_AGC, &val);
	Q_ASSERT_X(ret == 0, "SpeexPreprocessorImpl::set_agc", "speex error");
}

void SpeexPreprocessorImpl::set_vad(bool active)
{
	int val = active ? 1 : 0;
	const int ret = speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_SET_VAD, &val);
	Q_ASSERT_X(ret == 0, "SpeexPreprocessorImpl::set_vad", "speex error");
}

void SpeexPreprocessorImpl::set_dereverb(bool active)
{
	int val = active ? 1 : 0;
	const int ret = speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_SET_DEREVERB, &val);
	Q_ASSERT_X(ret == 0, "SpeexPreprocessorImpl::set_dereverb", "speex error");
}

bool SpeexPreprocessorImpl::get_denoise()
{
	int val;
	const int ret = speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_GET_DENOISE, &val);
	Q_ASSERT_X(ret == 0, "SpeexPreprocessorImpl::get_denoise", "speex error");
	return val == 1;
}

bool SpeexPreprocessorImpl::get_agc()
{
	int val;
	const int ret = speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_GET_AGC, &val);
	Q_ASSERT_X(ret == 0, "SpeexPreprocessorImpl::get_agc", "speex error");
	return val == 1;
}

bool SpeexPreprocessorImpl::get_vad()
{
	int val;
	const int ret = speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_GET_VAD, &val);
	Q_ASSERT_X(ret == 0, "SpeexPreprocessorImpl::get_vad", "speex error");
	return val == 1;
}

bool SpeexPreprocessorImpl::get_dereverb()
{
	int val;
	const int ret = speex_preprocess_ctl(_preprocess_state, SPEEX_PREPROCESS_GET_DEREVERB, &val);
	Q_ASSERT_X(ret == 0, "SpeexPreprocessorImpl::get_dereverb", "speex error");
	return val == 1;
}