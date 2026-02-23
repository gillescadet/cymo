//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_COMMON_PLAYER_FACTORY_H
#define CYMO_DIAPO_COMMON_PLAYER_FACTORY_H

#include "cymo_core.h"

#include "cymo_diapo_media_player_factory.h"

namespace CYMO
{

	//DiapoCommonPlayerFactory
	class CYMO_CORE_API DiapoCommonPlayerFactory : public DiapoMediaPlayerFactory
	{
	public:
		DiapoCommonPlayerFactory();
		virtual ~DiapoCommonPlayerFactory();

	public:
		DiapoMediaPlayer *create_media_player(Archive *archive, int &duration, bool &has_audio, bool &has_image);
	};

}

#endif //CYMO_DIAPO_COMMON_PLAYER_FACTORY_H