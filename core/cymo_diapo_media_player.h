//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_MEDIA_PLAYER_H
#define CYMO_DIAPO_MEDIA_PLAYER_H

#include "cymo_core.h"

#include "cymo_adaptative_media_layer.h"

#include <QVector>

namespace CYMO
{

	class Archive;
	class MediaFrame;
	class MediaSound16;
	class NetStreamPack;

	//DiapoMediaPlayer
	class CYMO_CORE_API DiapoMediaPlayer : public AdaptativeMediaLayer
	{
	public:
		DiapoMediaPlayer(Archive *archive);
		virtual ~DiapoMediaPlayer();

	public:
		NetStreamPack *pack() { return _pack; }		

	public:
		virtual MediaFrame *get_next_frame() = 0;
		virtual MediaSound16 *get_next_sound() = 0;
		virtual void initialise() = 0;
		virtual void mute(bool muted) = 0;
		virtual void play() = 0;
		virtual float position() = 0;
		virtual void set_duration(float duration) = 0;
		virtual void set_position(float position) = 0;
		virtual void stop() = 0;
		virtual void update(float delta) = 0;				

	protected:
		Archive *_archive;
		NetStreamPack *_pack;
	};

}

#endif //CYMO_DIAPO_MEDIA_PLAYER_H