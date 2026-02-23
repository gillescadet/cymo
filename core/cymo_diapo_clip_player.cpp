//Gilles Cadet (January 2010)

#include "cymo_diapo_clip_player.h"

#include "cymo_adaptative_clip.h"
#include "cymo_archive.h"
#include "cymo_archive_manager.h"
#include "cymo_file_stream.h"
#include "cymo_net_client_data_stream.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_stream_manager.h"

#include <QtDebug>
#include <QUrl>

using namespace CYMO;

//DiapoClipPayer

DiapoClipPayer::DiapoClipPayer(float buffer_duration, Archive *archive, bool has_audio, bool has_image) : DiapoMediaPlayer(archive),
_buffer_duration(buffer_duration),
_adaptative_clip(NULL),
_play_queried(false),
_has_audio(has_audio), 
_has_image(has_image)
{
}

DiapoClipPayer::~DiapoClipPayer()
{
	if (_adaptative_clip)
		delete _adaptative_clip;
}

bool DiapoClipPayer::_check_clip()
{
	if (!_adaptative_clip) {
		_adaptative_clip = new AdaptativeClip("SWITCH", _buffer_duration);
		const int clip_duration = ArchiveManager::instance()->date_to_ms(_archive->properties().value("duration", 0));
		for (int i = 0; i < _archive->get_item_count(); i++) {
			ArchiveItem *archive_item = _archive->get_item(i);
			const bool audio = _has_audio && archive_item->mime() == "Ogg Vorbis";
			const bool video = _has_image && archive_item->mime() == "Ogg Theora";			
			if (audio || video) {			
				int byte_count;
				QSize image_size;
				DataStream *stream = NetStreamManager::instance()->get_stream(pack(), archive_item, byte_count, image_size);
				if (stream) {
					int kbps = 0;
					if (clip_duration)
						kbps = (byte_count>>7) / (clip_duration*0.001);				
					_adaptative_clip->add_stream(stream, audio, video, kbps, image_size);
				}
			}
		}
	}
	return _adaptative_clip->main_clip() != NULL;
}

void DiapoClipPayer::initialise()
{
	_check_clip();
}

void DiapoClipPayer::play()
{
	if (!_check_clip())
		return;
	if (!_adaptative_clip->is_initialised())
		_play_queried = true;
	else {
		_adaptative_clip->main_clip()->play();
		if (_adaptative_clip->main_clip()->status() != MCS_PLAYING)
			qWarning() << "[DiapoClipPayer::play] " + _archive->name() + " not started (status " + qNum(_adaptative_clip->main_clip()->status()) + ")";
		_play_queried = false;
	}
}

float DiapoClipPayer::position()
{
	if (!_check_clip())
		return 0;
	return _adaptative_clip->main_clip()->position();
}

void DiapoClipPayer::set_duration(float duration)
{
	if (!_check_clip())
		return;
	_adaptative_clip->main_clip()->set_duration(duration);
	//for coherency, this query could only be cleared by a call to stop() or a successful call play()
	//_play_queried = false;
}

void DiapoClipPayer::set_position(float position)
{
	if (!_check_clip())
		return;
	_adaptative_clip->main_clip()->seek(position);
	//set_position can be called after play, so we might not clear the query
	//_play_queried = false; 
}

void DiapoClipPayer::stop()
{
	if (!_check_clip())
		return;
	_adaptative_clip->main_clip()->stop();
	//ok, cancel the play query
	_play_queried = false;
}

void DiapoClipPayer::update(float delta)
{
	if (!_check_clip())
		return;
	if (_play_queried && _adaptative_clip->is_initialised()) {
		_adaptative_clip->main_clip()->play();
		_play_queried = false;
	}
	_adaptative_clip->main_clip()->add_playback_time(delta);
}

AdaptativeImageInterface *DiapoClipPayer::get_adaptative_image_interface()
{
	if (_adaptative_clip)
		return _adaptative_clip->get_adaptative_image_interface();
	return NULL;
}

AdaptativeSoundInterface *DiapoClipPayer::get_adaptative_sound_interface()
{
	if (_adaptative_clip)
		return _adaptative_clip->get_adaptative_sound_interface();
	return NULL;
}

MediaFrame *DiapoClipPayer::get_next_frame()
{
	if (_adaptative_clip && _adaptative_clip->main_clip())
		return _adaptative_clip->main_clip()->get_next_frame();
	return NULL;
}

MediaSound16 *DiapoClipPayer::get_next_sound()
{
	if (_adaptative_clip && _adaptative_clip->main_clip())
		return _adaptative_clip->main_clip()->get_next_sound();
	return NULL;
}

void DiapoClipPayer::mute(bool muted)
{
	if (_adaptative_clip && _adaptative_clip->main_clip())
		_adaptative_clip->main_clip()->mute(muted);
}