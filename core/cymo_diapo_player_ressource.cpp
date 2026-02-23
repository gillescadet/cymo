//Gilles Cadet (January 2010)

#include "cymo_diapo_player_ressource.h"

#include "cymo_archive.h"
#include "cymo_archive_manager.h"
#include "cymo_diapo_media_node.h"
#include "cymo_diapo_media_player.h"
#include "cymo_diapo_player_manager.h"

namespace CYMO
{

	//DiapoMediaPlayerInfo
	struct DiapoMediaPlayerInfo
	{
		DiapoMediaPlayerInfo(DiapoMediaPlayer *a_media_player, int a_duration, bool a_has_audio, bool a_has_image) : 
	media_player(a_media_player), 
		duration(a_duration), 
		has_audio(a_has_audio),
		has_image(a_has_image)
	{}
	DiapoMediaPlayer *media_player;
	int duration;
	bool has_audio;
	bool has_image;
	};

}

using namespace CYMO;


//DiapoPlayerRessource

DiapoPlayerRessource::DiapoPlayerRessource()
{
}

DiapoPlayerRessource::~DiapoPlayerRessource()
{
	clear();
}

bool DiapoPlayerRessource::add_media(const QString &ressource, int &duration, bool &has_audio, bool &has_image)
{	
	DiapoMediaPlayerInfo *info = _media_player_infos.value(ressource, NULL);
	if (info) { //check existing ressource
		//fixme: the duration can be updated by the media player factory. How to do that? Must be fixed later.
		//duration = info->duration;
		has_audio = info->has_audio;
		has_image = info->has_image;
		return true;
	}
	//find ressource
	Archive *archive = ArchiveManager::instance()->get_archive_by_name(ressource);
	if (!archive)
		return false;
	DiapoMediaPlayer *media_player = DiapoPlayerManager::instance()->create_media_player(archive, duration, has_audio, has_image);
	if (media_player) {
		_media_player_infos.insert(ressource, new DiapoMediaPlayerInfo(media_player, duration, has_audio, has_image));
		return true;
	}
	return false;
}


DiapoMediaPlayer *DiapoPlayerRessource::get_media_player(DiapoMediaNode *media_node) const
{
	DiapoMediaPlayerInfo *info = _media_player_infos.value(media_node->ressource(), NULL);
	if (info)
		return info->media_player;
	return NULL;
}

void DiapoPlayerRessource::clear()
{
	for (QHash<QString, DiapoMediaPlayerInfo *>::iterator it = _media_player_infos.begin(); it != _media_player_infos.end(); ++it) {
		delete (*it)->media_player;
		delete *it;
	}
	_media_player_infos.clear();
}