//Gilles Cadet (January 2010)

#include "cymo_diapo_media_player.h"

#include "cymo_net_handle_factory.h"
#include "cymo_net_stream_manager.h"

using namespace CYMO;

DiapoMediaPlayer::DiapoMediaPlayer(Archive *archive) :
_archive(archive)
{
	_pack = NetStreamManager::instance()->create_stream_pack();
}

DiapoMediaPlayer::~DiapoMediaPlayer()
{
	NetStreamManager::instance()->destroy_stream_pack(_pack);
}