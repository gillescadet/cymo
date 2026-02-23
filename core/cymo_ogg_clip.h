//Gilles Cadet (August 2009)

#ifndef CYMO_OGG_CLIP_H
#define CYMO_OGG_CLIP_H

#include "cymo_core.h"

#include "cymo_media_clip.h"

namespace CYMO
{

	class OggClipImpl;

	//OggClip
	struct CYMO_CORE_API OggClipStats
	{
	public:
		MediaClipStatus status;
		float real_time;
		float playback_time;
		float playback_speed;
		int loop_count;
		int dropped_video_count;
		int dropped_audio_count;
		float decoded_video_min_time;
		float decoded_video_max_time;
		int decoded_video_count;
		float decoded_audio_min_time;
		float decoded_audio_max_time;	
		int decoded_audio_count;
		bool operator ==(const OggClipStats &stats) {
			return memcmp(this, &stats, sizeof(OggClipStats)) == 0;
		}
	};

	//OggClip
	class CYMO_CORE_API OggClip : public MediaClip
	{

		Q_OBJECT

	public:		
		void build_seek_table();
		void get_stats(OggClipStats &stats);		
		bool load_seek_table(const QString &file_name);
		bool save_seek_table(const QString &file_name);

	public: //overriden slots from MediaClip
		void flush();
		void pause();
		void play();
		void stop();
		void seek(float position);

	public: //overriden from MediaClip
		void add_playback_time(float elapsed_time);		
		float last_buffered_position();
		void set_playback_time(float playback_time);
		float duration();
		float position();		
		bool has_audio() const;
		bool has_video() const;
		void initialise(DataStream *stream, float buffer_duration, int audio_frame_size = 0);		
		AudioFormat audio_format() const;		
		MediaSound16 *get_next_sound(float tmin = 0.000f, float tmax = 0.250f);
		MediaFrame *get_next_frame(float tmin = -0.010f, float tmax = 0.005f);		
		VideoFormat video_format() const;
		void mute(bool mute);
		bool muted() const;
		bool playback_ready() const;
		void set_duration(float duration);
		void release_sound(MediaSound16 *sound);
		void release_frame(MediaFrame *frame);				

	protected:
		OggClip(const QString &type_name, bool need_audio, bool need_video);
		virtual ~OggClip();
		
	protected: //overriden from MediaClip
		void clear();
		bool process(MediaPool *media_pool);
		void process_initialisation();
		void process_seek();

	private:
		OggClipImpl *_d;

		friend class MediaManager;
	};

}

#endif //CYMO_OGG_CLIP_H