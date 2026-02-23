//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_CLIP_PLAYER_H
#define CYMO_DIAPO_CLIP_PLAYER_H

#include "cymo_core.h"

#include "cymo_diapo_media_player.h"
#include "cymo_media_clip.h"

namespace CYMO
{

	class AdaptativeClip;

	//DiapoClipPayer
	class CYMO_CORE_API DiapoClipPayer : public DiapoMediaPlayer
	{
	public:
		DiapoClipPayer(float buffer_duration, Archive *archive, bool has_audio,  bool has_image);
		virtual ~DiapoClipPayer();

	public: //overriden from DiapoMediaPlayer
		MediaFrame *get_next_frame();
		MediaSound16 *get_next_sound();
		void initialise();
		void mute(bool muted);
		void play();
		float position();
		void set_duration(float duration);
		void set_position(float position);		
		void stop();
		void update(float delta);

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface();
		AdaptativeSoundInterface *get_adaptative_sound_interface();

	private:
		bool _check_clip();

	private:
		AdaptativeClip *_adaptative_clip;
		const float _buffer_duration;
		bool _play_queried;
		bool _has_audio;
		bool _has_image;
	};

}

#endif //CYMO_DIAPO_CLIP_PLAYER_H