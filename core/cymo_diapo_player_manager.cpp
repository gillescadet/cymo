//Gilles Cadet (January 2010)

#include "cymo_diapo_player_manager.h"

#include "cymo_diapo_media_player.h"
#include "cymo_diapo_common_player_factory.h"
#include "cymo_diapo_player.h"
#include "cymo_diapo_player_ressource.h"

using namespace CYMO;

//DiapoPlayerManager

template<>
DiapoPlayerManager *Singleton<DiapoPlayerManager>::_instance = NULL;

DiapoPlayerManager::DiapoPlayerManager() : 
_common_player_factory(new DiapoCommonPlayerFactory)
{
	register_media_player_factory(_common_player_factory);
}

DiapoPlayerManager::~DiapoPlayerManager()
{
	for (int i = 0; i < _player_ressources.size(); i++)
		delete _player_ressources[i];
	for (int i = 0; i < _players.size(); i++)
		delete _players[i];
	delete _common_player_factory;
}

DiapoPlayer *DiapoPlayerManager::create_player()
{
	DiapoPlayer *player = new DiapoPlayer;
	_players.append(player);
	return player;
}

void DiapoPlayerManager::destroy_player(DiapoPlayer *player)
{
	const int index = _players.indexOf(player);
	if (index >= 0) {
		_players.remove(index);
		delete player;
	}
}

DiapoPlayerRessource *DiapoPlayerManager::create_player_ressource()
{
	DiapoPlayerRessource *player_ressource = new DiapoPlayerRessource;
	_player_ressources.append(player_ressource);
	return player_ressource;
}

void DiapoPlayerManager::destroy_player_ressource(DiapoPlayerRessource *player_ressource)
{
	const int index = _player_ressources.indexOf(player_ressource);
	if (index >= 0) {
		_player_ressources.remove(index);
		delete player_ressource;
	}
}

void DiapoPlayerManager::register_media_player_factory(DiapoMediaPlayerFactory *media_player_factory)
{
	if (_media_player_factories.indexOf(media_player_factory) < 0)
		_media_player_factories.append(media_player_factory);
}

DiapoMediaPlayer *DiapoPlayerManager::create_media_player(Archive *archive, int &duration, bool &has_audio, bool &has_image)
{
	for (int i = 0; i < _media_player_factories.size(); i++) {
		DiapoMediaPlayer *media_player = _media_player_factories[i]->create_media_player(archive, duration, has_audio, has_image);
		if (media_player)
			return media_player;
	}
	return NULL;
}
