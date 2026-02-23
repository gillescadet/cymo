//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_PLAYER_MANAGER_H
#define CYMO_DIAPO_PLAYER_MANAGER_H

#include "cymo_core.h"

#include "cymo_diapo_media_player_factory.h"
#include "cymo_singleton.h"

#include <QVector>

namespace CYMO
{

	class Archive;
	class DiapoCommonPlayerFactory;
	class DiapoMediaPlayer;	
	class DiapoPlayer;
	class DiapoPlayerRessource;

	//DiapoMediaPlayerManager
	class CYMO_CORE_API DiapoPlayerManager : public Singleton<DiapoPlayerManager>, public DiapoMediaPlayerFactory
	{
	public:		
		DiapoMediaPlayer *create_media_player(Archive *archive, int &duration, bool &has_audio, bool &has_image);
		DiapoPlayer *create_player();
		DiapoPlayerRessource *create_player_ressource();
		void destroy_player(DiapoPlayer *player);
		void destroy_player_ressource(DiapoPlayerRessource *player_ressource);
		void register_media_player_factory(DiapoMediaPlayerFactory *media_player_factory);

	private:
		DiapoPlayerManager();
		virtual ~DiapoPlayerManager();

	private:
		QVector<DiapoPlayer *> _players;
		QVector<DiapoPlayerRessource *> _player_ressources;
		QVector<DiapoMediaPlayerFactory *> _media_player_factories;
		DiapoCommonPlayerFactory *_common_player_factory;

		friend class Singleton<DiapoPlayerManager>;
	};

}

#endif //CYMO_DIAPO_PLAYER_MANAGER_H
