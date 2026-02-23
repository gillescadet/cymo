//Gilles Cadet (August 2009)

#ifndef CYMO_SWITCH_CLIP_H
#define CYMO_SWITCH_CLIP_H

#include "cymo_core.h"
#include "cymo_media_clip.h"

namespace CYMO
{

	class CYMO_CORE_API SwitchClip : public MediaClip
	{
		Q_OBJECT

	public slots: //overriden from MediaClip
		void flush();
		void pause();
		void play();
		void stop();
		void seek(float position);

	public: //overriden from MediaClip
		void add_playback_time(float elapsed_time);
		float duration();	
		AudioFormat audio_format() const;
		MediaFrame *get_next_frame(float tmin = -0.010f, float tmax = 0.005f);
		MediaSound16 *get_next_sound(float tmin = 0.000f, float tmax = 0.250f);
		VideoFormat video_format() const;
		bool has_audio() const;
		bool has_video() const;
		void initialise(DataStream *stream, float buffer_duration, int audio_frame_size = 0);
		bool is_schedulable() const { return false; }
		float last_buffered_position();
		void mute(bool mute);
		bool muted() const;
		bool playback_ready() const;
		float position();
		void release_frame(MediaFrame *frame);
		void release_sound(MediaSound16 *sound);
		void set_duration(float duration);
		void set_playback_time(float playback_time);								

	public:
		void switch_audio_clip(MediaClip *audio_clip);
		void switch_video_clip(MediaClip *video_clip);
	
	public:
		SwitchClip(const QString &type_name, bool need_audio, bool need_video);
		virtual ~SwitchClip();
	
	protected:
		void clear();
		bool process(MediaPool *media_pool);
		void process_initialisation();
		void process_seek();

	private slots:
		void on_clip_flushing();
		void on_clip_playing();
		void on_clip_paused();
		void on_clip_seeking();
		void on_clip_stopped();

	private:
		void *_clip_get_next_media(MediaClip *clip, bool audio, float tmin, float tmax);
		void _connect_clip(MediaClip *clip);
		void _disconnect_clip(MediaClip *clip);	
		void _force_switch(MediaClip **clips);
		void *_get_next_media(MediaClip **clips, bool audio, float tmin, float tmax);
		bool _playback_ready() const;
		void _switch_clip(MediaClip **clips, MediaClip *clip);
		void _update_status();

	private:
		MediaClip * _audio_clips[3];
		MediaClip * _video_clips[3];
		float _time_target;
		bool _muted;
		bool _audio_transition;
		bool _video_transition;
	};

}

#endif //CYMO_SWITCH_CLIP_H