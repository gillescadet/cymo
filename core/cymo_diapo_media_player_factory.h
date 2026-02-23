//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_MEDIA_PLAYER_FACTORY_H
#define CYMO_DIAPO_MEDIA_PLAYER_FACTORY_H

namespace CYMO
{

	class Archive;
	class DiapoMediaPlayer;

	//DiapoMediaPlayerFactory
	class CYMO_CORE_API DiapoMediaPlayerFactory
	{
	public:
		virtual DiapoMediaPlayer *create_media_player(Archive *archive, int &duration, bool &has_audio, bool &has_image) = 0;
	};
}

#endif //CYMO_DIAPO_MEDIA_PLAYER_FACTORY_H