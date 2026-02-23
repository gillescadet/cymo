//Gilles Cadet (August 2009)

#include "cymo_switch_clip.h"

#include <float.h>

using namespace CYMO;

//SwitchClip

SwitchClip::SwitchClip(const QString &type_name, bool need_audio, bool need_video) : MediaClip(type_name, need_audio, need_video),
_muted(false),
_audio_transition(false),
_video_transition(false)
{
	for (int i = 0; i < 3; i++) {
		_audio_clips[i] = NULL;
		_video_clips[i] = NULL;
	}
}

SwitchClip::~SwitchClip()
{
	clear();
}

void SwitchClip::_force_switch(MediaClip **clips)
{
	if (clips[2]) { //move waiting clip to current clip
		if (clips[0])
			_disconnect_clip(clips[0]);
		clips[0] = clips[2];
		clips[2] = NULL;
		if (clips[1]) { //remove obsolete next clip
			_disconnect_clip(clips[1]);
			clips[1] = NULL;
		}
	}
	else if (clips[1]) { //move next clip to current clip
		if (clips[0])
			_disconnect_clip(clips[0]);
		clips[0] = clips[1];
		clips[1] = NULL;
	}
}

void SwitchClip::flush()
{
	Q_ASSERT_X(false, "SwitchClip::flush", "not supported");
}

void SwitchClip::pause()
{
	_update_status();
	if (status() == (NOT_READY_STATUS | MCS_SEEKING)) 
		return;
	_audio_transition = false;
	_video_transition = false;
	for (int i = 0; i < 2; i++) {
		if (_audio_clips[i]) 
			_audio_clips[i]->pause();
		if (_video_clips[i]) 
			_video_clips[i]->pause();
	}
	//indirect status update
}

void SwitchClip::play()
{
	_update_status();
	if (status() == (NOT_READY_STATUS | MCS_SEEKING)) 
		return;
	_audio_transition = false;
	_video_transition = false;
	if (status() == MCS_STOPPED) { //from stopped status
		_force_switch(_audio_clips);
		_force_switch(_video_clips);
		if (_audio_clips[0])
			_audio_clips[0]->play();
		if (_video_clips[0])
			_video_clips[0]->play();
	}
	else if (status() == MCS_PAUSED) { //from paused status
		if (_audio_clips[1]) {
			_audio_clips[0]->flush();
			_audio_clips[1]->play();
		}
		else if (_audio_clips[0])
			_audio_clips[0]->play();
		if (_video_clips[1]) {
			_video_clips[0]->flush();
			_video_clips[1]->play();
		}
		else if (_video_clips[0])
			_video_clips[0]->play();
	}
	//indirect status update
}

void SwitchClip::stop()
{
	_update_status();
	if (status() == (NOT_READY_STATUS | MCS_SEEKING)) return;	
	_audio_transition = false;
	_video_transition = false;
	_force_switch(_audio_clips);
	_force_switch(_video_clips);
	if (_audio_clips[0]) 
		_audio_clips[0]->stop();
	if (_video_clips[0]) 
		_video_clips[0]->stop();
	//indirect status update
}

void SwitchClip::seek(float position)
{
	_update_status();
	_audio_transition = false;
	_video_transition = false;
	if (status() == (NOT_READY_STATUS | MCS_SEEKING)) return;	
	_force_switch(_audio_clips);
	_force_switch(_video_clips);
	if (_audio_clips[0]) 
		_audio_clips[0]->seek(position);
	if (_video_clips[0]) 
		_video_clips[0]->seek(position);
	//indirect status update
}

float SwitchClip::duration()
{
	float duration = 0.0f;
	if (_audio_clips[0]) 
		duration = __max(duration, _audio_clips[0]->duration());
	if (_video_clips[0]) 
		duration = __max(duration, _video_clips[0]->duration());
	return 0.0f;
}

bool SwitchClip::has_audio() const
{ 
	return _audio_clips[0] != NULL;
}

bool SwitchClip::has_video() const
{
	return _video_clips[0] != NULL;
}

void SwitchClip::initialise(DataStream *stream, float buffer_duration, int audio_frame_size)
{
	Q_ASSERT_X(false, "SwitchClip::initialise", "not supported");
}

float SwitchClip::position()
{
	float t_audio = FLT_MAX, t_video = FLT_MAX;
	if (_audio_clips[0])
		t_audio = _audio_clips[0]->position();
	if (_video_clips[0])
		t_video = _video_clips[0]->position();
	return __min(t_audio, t_video);
}

void SwitchClip::clear()
{
	for (int i = 0; i < 3; i++) {
		if (_audio_clips[i]) {
			_audio_clips[i]->stop();
			_disconnect_clip(_audio_clips[i]);
			_audio_clips[i] = NULL;
		}
		if (_video_clips[i]) {
			_video_clips[i]->stop();
			_disconnect_clip(_video_clips[i]);
			_video_clips[i] = NULL;
		}
	}
}

bool SwitchClip::process(MediaPool *media_pool)
{
	Q_ASSERT_X(false, "SwitchClip::process", "not supported");
	return false;
}

void SwitchClip::process_initialisation()
{
	Q_ASSERT_X(false, "SwitchClip::process_initialisation", "not supported");
}

void SwitchClip::process_seek()
{
	Q_ASSERT_X(false, "SwitchClip::process_seek", "not supported");
}

void SwitchClip::_connect_clip(MediaClip *clip)
{
	connect(clip, SIGNAL(flushing()), this, SLOT(on_clip_flushing()));
	connect(clip, SIGNAL(playing()), this, SLOT(on_clip_playing()));
	connect(clip, SIGNAL(paused()), this, SLOT(on_clip_paused()));
	connect(clip, SIGNAL(seeking()), this, SLOT(on_clip_seeking()));
	connect(clip, SIGNAL(stopped()), this, SLOT(on_clip_stopped()));
}

void SwitchClip::_disconnect_clip(MediaClip *clip)
{	
	disconnect(clip, SIGNAL(flushing()), this, SLOT(on_clip_flushing()));
	disconnect(clip, SIGNAL(playing()), this, SLOT(on_clip_playing()));
	disconnect(clip, SIGNAL(paused()), this, SLOT(on_clip_paused()));
	disconnect(clip, SIGNAL(seeking()), this, SLOT(on_clip_seeking()));
	disconnect(clip, SIGNAL(stopped()), this, SLOT(on_clip_stopped()));
	clip->stop();
}

void SwitchClip::_switch_clip(MediaClip **clips, MediaClip *clip)
{	
	Q_ASSERT_X(!(clip->status() & DEAD_STATUS), "SwitchClip::_switch_clip", "clip must not be dead");
	if (clip == clips[2]) //nothing to do
		return;
	if (clips[2]) { //cancel clips[2]
		_disconnect_clip(clips[2]);
		clips[2] = NULL;
	}
	if (clip == clips[1]) //same as pending transition: nothing to do
		return;
	if (clip == clips[0]) { //same as playing
		if (clips[1]) { //cancel pending transition
			clips[0]->play();
			_disconnect_clip(clips[1]);
			clips[1] = NULL;
		}		
		return;
	}	
	clips[2] = clip;
	_connect_clip(clip);
	if (status() == MCS_NONE && (clip->status() != MCS_INITIALISING)) //this is the first clip, now we are ready to play
		set_status(MCS_STOPPED);
}

void SwitchClip::switch_audio_clip(MediaClip *audio_clip)
{
	for (int i = 0; i < 3; i++) //clip must not be already added in video clips
		if (_video_clips[i] == audio_clip)
			return;
	_switch_clip(_audio_clips, audio_clip);
}

void SwitchClip::switch_video_clip(MediaClip *video_clip)
{
	for (int i = 0; i < 3; i++) //clip must not be already added in video clips
		if (_audio_clips[i] == video_clip)
			return;
	_switch_clip(_video_clips, video_clip);
}

void SwitchClip::add_playback_time(float elapsed_time)
{
	if (status() & NOT_READY_STATUS) return;
	if (!playback_ready() || elapsed_time <= 0.0f) return; 
	if (_video_clips[0]) { //video0 lead playback
		_video_clips[0]->add_playback_time(elapsed_time);
		set_playback_time(_video_clips[0]->position());
	}
	else if (_audio_clips[0]) { //audio0 lead playback
		_audio_clips[0]->add_playback_time(elapsed_time);
		set_playback_time(_audio_clips[0]->position());
	}	
}

void *SwitchClip::_clip_get_next_media(MediaClip *clip, bool audio, float tmin, float tmax)
{
	if (!playback_ready())
		return NULL;
	if (audio)
		return reinterpret_cast<void *>(clip->get_next_sound(tmin, tmax));
	return reinterpret_cast<void *>(clip->get_next_frame(tmin, tmax));
}

void *SwitchClip::_get_next_media(MediaClip **clips, bool audio, float tmin, float tmax)
{
	if (status() != MCS_PLAYING)
		return NULL;	
	if (clips[1]) { //made transition with next clip
		if (position() >= _time_target) {
			MediaClip *clip = clips[0];
			clips[0] = clips[1];
			clips[1] = NULL;	
			if (clip)
				_disconnect_clip(clip);
			_audio_transition = audio && _video_clips[0];
			_video_transition = !audio && _audio_clips[0];
		}
	}
	else if ((!audio || !_muted) && clips[2] && !(clips[2]->status() & NOT_READY_STATUS)) { //move waiting clip to next clip place
		Q_ASSERT_X(clips[0] != clips[2], "SwitchClip::_get_next_media", "switch with same clip");
		clips[1] = clips[2];
		clips[2] = NULL;
		if (clips[0])
			clips[0]->flush();
		clips[1]->stop();
		clips[1]->play();
		if (clips[0])
			_time_target = clips[0]->last_buffered_position();
		else
			_time_target = position();
		clips[1]->seek(_time_target);		
	}
	if (clips[0])
		return _clip_get_next_media(clips[0], audio, tmin, tmax);
	return NULL;
}

MediaFrame *SwitchClip::get_next_frame(float tmin, float tmax)
{
	MediaFrame *frame = reinterpret_cast<MediaFrame *>(_get_next_media(_video_clips, false, tmin, tmax));
	_video_transition &= !frame; //stop transition with the first frame
	return frame;
}

MediaSound16 *SwitchClip::get_next_sound(float tmin, float tmax)
{
	MediaSound16 *sound = reinterpret_cast<MediaSound16 *>(_get_next_media(_audio_clips, true, tmin, tmax));
	_audio_transition = !sound; //stop transition with the first sound
	return sound;
}

void SwitchClip::release_frame(MediaFrame *frame)
{
	Q_ASSERT_X(_video_clips[0], "SwitchClip::release_frame", "no video clip");
	_video_clips[0]->release_frame(frame);
}

void SwitchClip::release_sound(MediaSound16 *sound)
{
	Q_ASSERT_X(_audio_clips[0], "SwitchClip::release_sound", "no audio clip");
	_audio_clips[0]->release_sound(sound);
}

float SwitchClip::last_buffered_position()
{
	float t_audio = FLT_MAX, t_video = FLT_MAX;
	if (_audio_clips[0])
		t_audio = _audio_clips[0]->last_buffered_position();
	if (_video_clips[0])
		t_video = _video_clips[0]->last_buffered_position();
	return __min(t_audio, t_video);
}

void SwitchClip::set_duration(float duration)
{
	for (int i = 0; i < 2; i++) {
		if (_audio_clips[i]) 
			_audio_clips[i]->set_duration(duration);
		if (_video_clips[i]) 
			_video_clips[i]->set_duration(duration);
	}
}

void SwitchClip::set_playback_time(float playback_time)
{
	for (int i = 0; i < 2; i++) {
		if (_audio_clips[i]) 
			_audio_clips[i]->set_playback_time(playback_time);
		if (_video_clips[i]) 
			_video_clips[i]->set_playback_time(playback_time);
	}
	set_position(position());
}

void SwitchClip::_update_status()
{
	int status = 0;
	if (_audio_clips[0])
		status |= _audio_clips[0]->status();
	if (_video_clips[0])
		status |= _video_clips[0]->status();
	if (status & MCS_ERROR)
		set_status(MCS_ERROR);
	else if (status & MCS_NONE)
		set_status(MCS_NONE);
	else if (status & MCS_INITIALISING)
		set_status(MCS_INITIALISING);
	else if (status & MCS_SEEKING)
		set_status(MCS_SEEKING);
	else if (status & MCS_STOPPED)
		set_status(MCS_STOPPED);
	else if (status & MCS_PAUSED)
		set_status(MCS_PAUSED);
	else if (status & (MCS_FLUSHING | MCS_PLAYING))
		set_status(MCS_PLAYING);
	else
		set_status(MCS_STOPPED);
}

void SwitchClip::on_clip_flushing()
{
	_update_status();
}

void SwitchClip::on_clip_playing()
{
	_update_status();
}

void SwitchClip::on_clip_paused()
{
	_update_status();
}

void SwitchClip::on_clip_seeking()
{
	_update_status();
}

void SwitchClip::on_clip_stopped()
{
	_update_status();
}

bool SwitchClip::playback_ready() const
{
	return (!has_audio() || _audio_clips[0]->playback_ready() || _audio_transition) && (!has_video() || _video_clips[0]->playback_ready() || _video_transition);
}

void SwitchClip::mute(bool mute)
{
	_update_status();
	if (status() == (NOT_READY_STATUS | MCS_SEEKING)) return;
	if (_muted != mute) {
#if 0 //fixme: this is broken now. So, simple solution seems to be better solution...
		if (has_video()) {
			if (mute) {			
				_force_switch(_audio_clips);
				if (_audio_clips[0]) { //disconnect current audio and place it in the waiting place (locked by _muted)
					MediaClip *clip = _audio_clips[0];
					_audio_clips[0] = NULL;
					_disconnect_clip(clip);	
					switch_audio_clip(clip);
				}
			}
		}
		else 
#endif 
		{
			_force_switch(_audio_clips);
			if (_audio_clips[0])
				_audio_clips[0]->mute(mute);				
		}
		_muted = mute;
	}
}

bool SwitchClip::muted() const
{
	return _muted;
}

AudioFormat SwitchClip::audio_format() const
{
	if (status() & NOT_READY_STATUS || !_audio_clips[0])
		return AudioFormat();
	return _audio_clips[0]->audio_format();
}

VideoFormat SwitchClip::video_format() const
{
	if (status() & NOT_READY_STATUS || !_video_clips[0])
		return VideoFormat();
	return _video_clips[0]->video_format();
}