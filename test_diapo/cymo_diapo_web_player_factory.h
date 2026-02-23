//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_WEB_PLAYER_FACTORY_H
#define CYMO_DIAPO_WEB_PLAYER_FACTORY_H

#include "cymo_diapo_media_player_factory.h"

#include "cymo_archive.h"
#include "cymo_diapo_web_player.h"

#if 0

#define CYMO_DIAPO_WEB_PLAYER_FACTORY_DEFAULT_DURATION		2000

#endif

namespace CYMO
{

	//DiapoWebPlayerFactory
	class DiapoWebPlayerFactory : public DiapoMediaPlayerFactory
	{
	public:
		DiapoMediaPlayer *create_media_player(Archive *archive, int &duration, bool &has_audio, bool &has_image)
		{
			if (archive->type() == "Web" || archive->type() == "Text") {
#if 0
				if (duration < 0)
					duration = CYMO_DIAPO_WEB_PLAYER_FACTORY_DEFAULT_DURATION;
#endif
				has_image = true;
				return new DiapoWebPlayer(archive);
			}
			return NULL;
		}
	};

}

#endif //CYMO_DIAPO_WEB_PLAYER_FACTORY_H