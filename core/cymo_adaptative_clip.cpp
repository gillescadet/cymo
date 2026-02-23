//Gilles Cadet (January 2010)

#include "cymo_adaptative_clip.h"

#include "cymo_data_stream.h"
#include "cymo_media_manager.h"
#include "cymo_ogg_clip.h"
#include "cymo_switch_clip.h"

using namespace CYMO;

//AdaptativeClip

AdaptativeClip::AdaptativeClip(const QString &clip_type, float buffer_duration) : 
_buffer_duration(buffer_duration),
_current_audio_index(-1),
_current_video_index(-1)
{
	_main_clip = MediaManager::instance()->create_media_clip(clip_type);
}

AdaptativeClip::~AdaptativeClip()
{
	MediaManager::instance()->destroy_media_clip(_main_clip);
	for (int i = 0; i < _audio_clips.size(); i++)
		MediaManager::instance()->destroy_media_clip(_audio_clips[i]);
	for (int i = 0; i < _video_clips.size(); i++)
		MediaManager::instance()->destroy_media_clip(_video_clips[i]);
}

void AdaptativeClip::_init_stream(MediaClip *media_clip, DataStream *stream)
{
	media_clip->initialise(stream, _buffer_duration);
#if 1
	if (media_clip->type_name() == "OGG") {
		QString seek_file_name(stream->stream_name() + ".seek_table");
		CYMO::OggClip *ogg_glip = reinterpret_cast<CYMO::OggClip *>(media_clip);		
		const bool seek_table_loaded = ogg_glip->load_seek_table(seek_file_name);
		Q_ASSERT_X(seek_table_loaded, "AdaptativeClip::_init_stream", QString("no seek table for " + stream->stream_name()).toAscii());
	}
#endif
}

void AdaptativeClip::add_stream(DataStream *stream, bool audio, bool video, int level_weight, QSize level_size)
{
	if (_main_clip->type_name() == "SWITCH") { //add sub stream
		MediaClip *clip = MediaManager::instance()->create_media_clip("OGG", audio, !audio);
		_init_stream(clip, stream);
		if (audio) {	
			_audio_clips.append(clip);
			add_sound_stream(stream, level_weight);
			if (_audio_clips.size() == 1) { //init with the first audio stream
				reinterpret_cast<SwitchClip *>(_main_clip)->switch_audio_clip(clip);
				_current_audio_index = 0;
			}
		}
		else if (video) {
			_video_clips.append(clip);
			add_image_stream(stream, level_weight, level_size);
			if (_video_clips.size() == 1) { //init with the first video stream
				reinterpret_cast<SwitchClip *>(_main_clip)->switch_video_clip(clip);
				_current_video_index = 0;
			}
		}
	}
	else if (_main_clip->status() == MCS_NONE) { //add unique stream
		if (audio) {
			_audio_clips.append(_main_clip);
			add_sound_stream(stream, level_weight);
			_current_audio_index = 0;
		}
		if (video) {
			_video_clips.append(_main_clip);
			add_image_stream(stream, level_weight, level_size);
			_current_video_index = 0;
		}
		_init_stream(_main_clip, stream);
	}
}

int AdaptativeClip::get_sound_level() const
{
	if (_main_clip->muted())
		return -1;
	return _current_audio_index;
}

int AdaptativeClip::get_image_level() const
{
	return _current_video_index;
}

void AdaptativeClip::select_sound_level(int index)
{
	if (index != _current_audio_index && index >= 0 && index < _audio_clips.size()) {
		reinterpret_cast<SwitchClip *>(_main_clip)->switch_audio_clip(_audio_clips[index]);
		_current_audio_index = index;
	}
}

void AdaptativeClip::select_image_level(int index)
{
	if (index != _current_video_index && index >= 0 && index < _video_clips.size()) {
		reinterpret_cast<SwitchClip *>(_main_clip)->switch_video_clip(_video_clips[index]);
		_current_video_index = index;
	}
}

MediaClip *AdaptativeClip::main_clip()
{
	return _main_clip;
}

AdaptativeImageInterface *AdaptativeClip::get_adaptative_image_interface()
{
	return this;
}

AdaptativeSoundInterface *AdaptativeClip::get_adaptative_sound_interface()
{
	return this;
}

bool AdaptativeClip::is_initialised() const
{
	for (int i = 0; i < _audio_clips.size(); i++)
		if (_audio_clips[i]->status() & MediaClip::NOT_READY_STATUS)
			return false;
	for (int i = 0; i < _video_clips.size(); i++)
		if (_video_clips[i]->status() & MediaClip::NOT_READY_STATUS)
			return false;
	return true;
}