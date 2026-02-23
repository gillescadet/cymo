//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_PLAYER_RESSOURCE_H
#define CYMO_DIAPO_PLAYER_RESSOURCE_H

#include "cymo_core.h"

#include "cymo_diapo_media_ressource.h"

#include <QHash>

namespace CYMO
{

	class DiapoMediaNode;
	class DiapoMediaPlayer;
	struct DiapoMediaPlayerInfo;

	//DiapoPlayerRessource
	class CYMO_CORE_API DiapoPlayerRessource : public DiapoMediaRessource
	{
	private: //overriden from DiapoMediaRessource
		bool add_media(const QString &ressource, int &duration, bool &has_audio, bool &has_image);		

	public:
		void clear();
		DiapoMediaPlayer *get_media_player(DiapoMediaNode *media_node) const;

	private:	
		DiapoPlayerRessource();
		virtual ~DiapoPlayerRessource();

	private:
		QHash<QString, DiapoMediaPlayerInfo *> _media_player_infos;

		friend class DiapoPlayerManager;
	};

}

#endif //CYMO_DIAPO_PLAYER_RESSOURCE_H