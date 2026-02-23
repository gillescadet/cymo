//Gilles Cadet (August 2009)

#ifndef CYMO_OGG_CLIP_IMPL_H
#define CYMO_OGG_CLIP_IMPL_H

#include "cymo_core.h"

#include "cymo_audio_format.h"
#include "cymo_video_format.h"

#include <QQueue>
#include <QMutex>
#include <QTime>
#include <QSize>

#include "theora/theora.h"
#include "vorbis/codec.h"

#include <QVector>

class QImage;

namespace CYMO
{

	class DataStream;
	class OggClipStats;
	class MediaFrame;
	class MediaPool;
	class MediaSound16;

	//OggSeekPos
	struct OggSeekPos
	{
	public:
		OggSeekPos(int ap, float at) : p(ap), t(at)  {}
		int p;
		float t;		
	};

	//OggSeekTableState
	struct OggSeekTableState
	{
		int seek_pos;
		bool theora_first_page;
		int theora_begin_pos;
		int theora_last_begin_pos;
		int theora_last_pos;
		float theora_last_t;
		bool vorbis_first_page;
		int vorbis_begin_pos;
		int vorbis_last_pos;
		float vorbis_last_t;
		float max_time;
	};

	//OggClipImpl
	class OggClipImpl
	{
	public:
		OggClipImpl(bool need_audio, bool need_video, DataStream *stream, float max_buffer_duration, int audio_frame_size);
		virtual ~OggClipImpl();

	public:	
		bool are_buffers_empty() const { return _theora_buffer_duration == 0.0f && _vorbis_buffer_duration == 0.0f; }
		void build_seek_table();
		void clear_headers();
		void clear_vorbis();
		void clear_theora();
		void add_seek_table_key(int pos, float time);
		void clear_seek_table();
		float duration();
		int get_seek_table_count();
		void get_seek_table_key(int index, int &pos, float &time);		
		void init_build_seek_table();
		void init_headers();
		void init_seek(float position);
		void init_theora();
		void init_vorbis();
		void finalize_seek();	
		void mark_seek_table_ready();
		bool muted() const { return _muted; }
		void mute(bool mute);
		bool process(MediaPool *media_pool, bool &end_reached);
		bool process_build_seek_table();
		int process_read_headers();
		bool process_seek();
		void reset();
		void seek0(float position);
		void set_duration(float duration);

	public:
		float last_buffered_position();
		void get_stats(OggClipStats &stats);
		void update_theora_buffer_duration();
		void update_vorbis_buffer_duration();
		bool playback_ready() const { return (!has_theora || has_theora == 7) && (!has_vorbis || has_vorbis == 7 || _muted); }
		float playback_time() const { return _playback_time + _playback_offset; }
		void seek(float position);
		volatile int has_vorbis;
		volatile int has_theora;
		volatile bool theora_buffer_filled;
		volatile bool vorbis_buffer_filled;		
		volatile float playback_speed;
		volatile float _playback_time;
		volatile float _playback_offset;		
		QTime real_time;
		void vorbis_started() { has_vorbis |= 4; }
		void theora_started() { has_theora |= 4; }
		QMutex mutex;
		QQueue<MediaFrame *> free_frames;
		QQueue<MediaFrame *> decoded_frames;
		QQueue<MediaSound16 *> free_sounds;
		QQueue<MediaSound16 *> decoded_sounds;		
		AudioFormat audio_format;
		VideoFormat video_format;

	private:
		void _clear_decoded_frames();
		void _clear_decoded_sounds();
		void _queue_page(ogg_page *og);
		int _read_from_stream();
		int _position2seek(float position);
		int _float2short_pcm(const float &sample);
		void _process_theora(MediaPool *media_pool, ogg_packet &op);
		void _process_vorbis(MediaPool *media_pool, float **pcm, int sample_count);
		void _yuv2rgb_420(yuv_buffer &yuv, unsigned char *image, const QSize &image_size);

	private:	
		const int _max_header_page_to_read;
		//size_t _stream_seek0_offset;
		bool _need_audio;
		bool _need_video;
		DataStream *_stream;
		volatile float _max_buffer_duration;
		volatile float _theora_buffer_duration;
		volatile float _vorbis_buffer_duration;
		volatile float _sleep_duration;
		volatile int _dropped_theora;
		volatile int _dropped_vorbis;
		volatile int _loop_count;
		//ogg
		ogg_sync_state _oy;	
		//vorbis
		vorbis_comment _vc;
		vorbis_info _vi;
		ogg_stream_state _vo;
		vorbis_dsp_state _vd;
		vorbis_block _vb;
		ogg_int64_t _vorbis_granulepos;
		MediaSound16 *_partial_sound;
		int _audio_frame_size;
		int _max_sample_in_block;
		//theora
		theora_comment _tc;
		theora_info _ti;
		ogg_stream_state _to;
		theora_state _td;
		ogg_int64_t _theora_frame_pos;
		int _theora_granule_shift;
		ogg_int64_t _theora_granule_mask;
		float _theora_rate;
		//state vars
		bool _end_of_header;	
		int _page_count;
		bool _error;
		int _best_seek;
		float _best_pos;
		int _seek_p0;
		int _seek_p1;
		int _seek_pos;
		OggSeekTableState _seek_table_state;
		QVector<OggSeekPos *> _seek_positions;
		bool _make_seek_table;
		bool _seek_table_ready;
		bool _muted;
		float _duration;

	};

}

#endif //CYMO_OGG_CLIP_IMPL_H