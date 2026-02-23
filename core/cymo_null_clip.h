//Gilles Cadet (October 2009)

#ifndef CYMO_NULL_CLIP_H
#define CYMO_NULL_CLIP_H

#include "cymo_core.h"

#include "cymo_media_clip.h"

namespace CYMO
{

	//NullClip
	class CYMO_CORE_API NullClip : public MediaClip
	{

		Q_OBJECT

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
		void initialise(DataStream *stream, float buffer_duration);		
		bool is_processable() const { return false; }
		MediaSound16 *get_next_sound(float tmin = 0.000f, float tmax = 0.250f);
		MediaFrame *get_next_frame(float tmin = -0.010f, float tmax = 0.005f);		
		bool playback_ready() const;
		void release_sound(MediaSound16 *sound);
		void release_frame(MediaFrame *frame);				

	protected:
		NullClip(const QString &type_name, bool need_audio, bool need_video);
		virtual ~NullClip();
		
	protected: //overriden from MediaClip
		void clear();
		bool process();
		void process_initialisation();
		void process_seek();

	private:

		friend class MediaClipManager;
	};

}

#endif //CYMO_NULL_CLIP_H