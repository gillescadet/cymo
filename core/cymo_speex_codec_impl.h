//Gilles Cadet (November 2009)

#ifndef CYMO_SPEEX_CODEC_IMPL_H
#define CYMO_SPEEX_CODEC_IMPL_H

#include "cymo_core.h"

#include "speex/speex.h"
#include "speex/speex_echo.h"
#include "speex/speex_preprocess.h"

namespace CYMO
{

	//SpeexCoderImpl
	class SpeexCoderImpl
	{
	public:
		SpeexCoderImpl();
		virtual ~SpeexCoderImpl();

	public:
		int encode(const short *input_frame);
		int get_abr();
		int get_complexity();		
		bool get_dtx();
		bool get_vad();
		bool get_vbr();
		float get_vbr_quality();
		bool initialise(int sample_rate);
		void set_abr(int bitrate);
		void set_complexity(int complexity);
		void set_dtx(bool active);
		void set_vad(bool active);		
		void set_vbr(bool active);
		void set_vbr_quality(float quality);
		int write(char *output_buffer, int output_max_size);				

	public:
		int frame_size;
		
	private:
		void *_enc_state;
		SpeexBits _bits;
	};

	//SpeexDecoderImpl
	class SpeexDecoderImpl
	{
	public:
		SpeexDecoderImpl();
		virtual ~SpeexDecoderImpl();

	public:
		int decode(const char *input_buffer, int byte_count, short *output_frame);
		int get_activity();
		bool get_enhancement();
		bool initialise(int sample_rate);
		void set_enhancement(bool active);

	public:
		int frame_size;

	private:
		void *_dec_state;
		SpeexBits _bits;
	};

	//SpeexPreprocessorImpl
	class SpeexPreprocessorImpl
	{
	public:
		SpeexPreprocessorImpl();
		virtual ~SpeexPreprocessorImpl();

	public:		
		bool get_agc();
		bool get_denoise();
		bool get_dereverb();
		bool get_echo_residual_suppresssion();		
		bool get_vad();
		bool initialise(int frame_size, int sample_rate);
		int preprocess(short *inout_buffer);
		void suppress_echo(const short *captured_buffer, const short *played_buffer, short *filtered_buffer);
		void set_agc(bool active);
		void set_denoise(bool active);
		void set_dereverb(bool active);
		void set_echo_residual_suppresssion(bool active);
		void set_vad(bool active);		

	private:
		SpeexPreprocessState *_preprocess_state;		
		SpeexEchoState *_echo_state;
		int _frame_size;
	};

}

#endif //CYMO_SPEEX_CODEC_IMPL_H