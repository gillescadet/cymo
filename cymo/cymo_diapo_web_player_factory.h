//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_WEB_PLAYER_FACTORY_H
#define CYMO_DIAPO_WEB_PLAYER_FACTORY_H

#include "cymo_precompiler.h"

#include "cymo_diapo_media_player_factory.h"

namespace CYMO
{

	class Archive;
	class DiapoMediaPlayer;
	
	//DiapoWebPlayerFactory
	class DiapoWebPlayerFactory : public DiapoMediaPlayerFactory
	{
	public:
		DiapoMediaPlayer *create_media_player(Archive *archive, int &duration, bool &has_audio, bool &has_image);

	};

}

#endif //CYMO_DIAPO_WEB_PLAYER_FACTORY_H