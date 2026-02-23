//Gilles Cadet (January 2010)

#include "cymo_diapo_image_player.h"

#include "cymo_adaptative_image.h"
#include "cymo_archive.h"
#include "cymo_archive_manager.h"
#include "cymo_file_stream.h"
#include "cymo_net_client_remote_file.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_handle.h"
#include "cymo_net_stream_manager.h"
#include "cymo_media_image.h"

#include <QUrl>

using namespace CYMO;

#define CYMO_DIAPO_IMAGE_PLAYER_DURATION 2000

//DiapoImagePlayer

DiapoImagePlayer::DiapoImagePlayer(Archive *archive) : DiapoMediaPlayer(archive),
_adaptative_image(NULL)
{
}

DiapoImagePlayer::~DiapoImagePlayer()
{
	if (_adaptative_image)
		delete _adaptative_image;
}

bool DiapoImagePlayer::_check_image()
{
	if (!_adaptative_image) {
		_adaptative_image = new AdaptativeImage("SWITCH");
		for (int i = 0; i < _archive->get_item_count(); i++) {
			ArchiveItem *archive_item = _archive->get_item(i);
			int byte_count;
			QSize image_size;
			DataStream *stream = NetStreamManager::instance()->get_stream(pack(), archive_item, byte_count, image_size);			
			if (stream) {
				const int kbps = (byte_count>>7) / (CYMO_DIAPO_IMAGE_PLAYER_DURATION*0.001);
				_adaptative_image->add_stream(stream, kbps, image_size);
			}
		}
	}
	return _adaptative_image->main_image() != NULL;
}

void DiapoImagePlayer::initialise()
{
	_check_image();
}

void DiapoImagePlayer::play()
{
	if (!_check_image())
		return;
	_adaptative_image->main_image()->load();
}

float DiapoImagePlayer::position()
{
	return 0.0f;
}

void DiapoImagePlayer::set_position(float position)
{
}

void DiapoImagePlayer::stop()
{
	if (!_check_image())
		return;
	_adaptative_image->main_image()->unload();
}

void DiapoImagePlayer::update(float delta)
{
}

AdaptativeImageInterface *DiapoImagePlayer::get_adaptative_image_interface()
{
	if (_adaptative_image)
		return _adaptative_image->get_adaptative_image_interface();
	return NULL;
}

AdaptativeSoundInterface *DiapoImagePlayer::get_adaptative_sound_interface()
{
	return NULL;
}


MediaFrame *DiapoImagePlayer::get_next_frame()
{
	if (_adaptative_image && _adaptative_image->main_image())
		return _adaptative_image->main_image()->get_frame();
	return NULL;
}

MediaSound16 *DiapoImagePlayer::get_next_sound()
{
	return NULL;
}

void DiapoImagePlayer::mute(bool muted)
{
}