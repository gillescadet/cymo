//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_IMAGE_PLAYER_H
#define CYMO_DIAPO_IMAGE_PLAYER_H

#include "cymo_core.h"

#include "cymo_diapo_media_player.h"
#include "cymo_media_clip.h"

namespace CYMO
{

	class AdaptativeImage;

	//DiapoImagePlayer
	class CYMO_CORE_API DiapoImagePlayer : public DiapoMediaPlayer
	{
	public:
		DiapoImagePlayer (Archive *archive);
		virtual ~DiapoImagePlayer ();

	public: //overriden from DiapoMediaPlayer
		MediaFrame *get_next_frame();
		MediaSound16 *get_next_sound();
		void initialise();
		void mute(bool muted);
		void play();
		float position();
		void set_duration(float duration) {}
		void set_position(float position);
		void stop();
		void update(float delta);

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface();
		AdaptativeSoundInterface *get_adaptative_sound_interface();

	private:
		bool _check_image();

	private:
		AdaptativeImage *_adaptative_image;
	};

}

#endif //CYMO_DIAPO_IMAGE_PLAYER_H