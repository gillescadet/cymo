//Gilles Cadet (January 2010)

#include "cymo_diapo_player.h"

#include "cymo_archive.h"
#include "cymo_archive_manager.h"
#include "cymo_diapo.h"
#include "cymo_diapo_clip_player.h"
#include "cymo_diapo_image_player.h"
#include "cymo_diapo_media_node.h"
#include "cymo_diapo_media_player.h"
#include "cymo_diapo_player_listener.h"
#include "cymo_diapo_player_ressource.h"
#include "cymo_diapo_slide.h"
#include "cymo_media.h"

#include <QtDebug>

#define CYMO_DIAPO_PLAYER_PREFETCH_DURATION		2000

using namespace CYMO;

//DiapoPlayer

DiapoPlayer::DiapoPlayer() :
_diapo(NULL),
_cur_slide(NULL),
_position_ms(0),
_status(DPS_NONE),
_next_media_player(NULL),
_last_sound_weight(0),
_last_image_weight(0),
_last_image_size(QSize()),
_muted(false)
{
}

DiapoPlayer::~DiapoPlayer()
{
}

void DiapoPlayer::initialise(Diapo *diapo, DiapoPlayerRessource *player_ressource)
{
	if (_status != DPS_NONE)
		return;
	_diapo = diapo;
	_player_ressource = player_ressource;
	_status = DPS_INITIALISING;
	if (!_diapo->compile()) {
		qWarning() << "[DiapoPlayer::initialise] unable to compile diapo " + _diapo->name();
		_status = DPS_ERROR;
		return;
	}	
	_status = DPS_STOPPED;
}

void DiapoPlayer::play()
{
	if (_status != DPS_STOPPED)
		return;
	if (!_diapo->make_slides()) {
		qWarning() << "[DiapoPlayer::initialise] unable to make slides for channel " + _diapo->name();
		_status = DPS_ERROR;
		return;
	}
	_status = DPS_PLAYING;
	update(0.0f);
}

float DiapoPlayer::position()
{
	return _position_ms * 0.001f;
}

void DiapoPlayer::stop()
{
	set_position(0.0f);
}

void DiapoPlayer::mute(bool muted)
{
	if (_muted == muted)
		return;	
	DiapoMediaPlayer *media_player = _get_media_player(_cur_slide);
	if (media_player)
		media_player->mute(muted);
	_muted = muted;
}

void DiapoPlayer::set_position(float position)
{
	if (_status == DPS_PLAYING) {
		_status = DPS_STOPPED;
		if (_cur_slide) //stop cur slide
			_stop_cur_slide();
	}
	if (_status == DPS_STOPPED && position >= 0.0f)	
		_position_ms = position * 1000;
}

DiapoSlide *DiapoPlayer::_get_slide(int position)
{
	DiapoSlide *first_slide = _cur_slide;
	if (!first_slide || first_slide->date() > position)
		first_slide = _diapo->get_first_slide();
	while (first_slide && first_slide->date() + first_slide->duration3() <= position)
		first_slide = _diapo->get_next_slide(first_slide);
	if (first_slide && first_slide->date() > position + CYMO_DIAPO_PLAYER_PREFETCH_DURATION) //early
		return NULL;
	return 	first_slide;
}

DiapoMediaPlayer *DiapoPlayer::_get_media_player(DiapoSlide *slide)
{
	if (slide && slide->node()->type() == DSNT_MEDIA)
		return _player_ressource->get_media_player(static_cast<DiapoMediaNode *>(slide->node()));
	return NULL;
}

const DiapoMediaPlayer *DiapoPlayer::_get_media_player(DiapoSlide *slide) const 
{
	if (slide && slide->node()->type() == DSNT_MEDIA)
		return _player_ressource->get_media_player(static_cast<DiapoMediaNode *>(slide->node()));
	return NULL;
}

void DiapoPlayer::_stop_cur_slide()
{
	DiapoMediaPlayer *media_player = _get_media_player(_cur_slide);
	if (media_player)
		media_player->stop();
	emit stopped(_cur_slide);
	_cur_slide = NULL;
}

void DiapoPlayer::update(float delta_time)
{
	if (_status != DPS_PLAYING)
		return;
	_position_ms += delta_time * 1000;
	DiapoSlide *new_slide = _get_slide(_position_ms);
	if (new_slide != _cur_slide) {				
		if (_cur_slide) //stop old
			_stop_cur_slide();
		_cur_slide = new_slide;		
		if (_cur_slide) { //start new
			DiapoMediaPlayer *media_player = _get_media_player(_cur_slide);
			if (media_player) {
				media_player->set_duration(_cur_slide->duration3() * 0.001f);
				media_player->mute(_muted);				
				media_player->play();
				if (_cur_slide->date() < _position_ms - 15) //need to adjust position
					media_player->set_position((_position_ms - _cur_slide->date()) * 0.001f);
				else
					media_player->set_position(0.0f);				
			}
			emit playing(_cur_slide);
		}		
		_next_media_player = NULL;
	}
	else if (_cur_slide) {
		//update current media
		DiapoMediaPlayer *current_media_player = _get_media_player(_cur_slide);
		if (current_media_player) {
			if (_cur_slide->date() > _position_ms) //early
				current_media_player->update(0.0f);
			else
				current_media_player->update(delta_time);
		}
		//prepare next slide
		if (!_next_media_player) {
			DiapoSlide *next_slide = _diapo->get_next_slide(_cur_slide);
			if (next_slide && next_slide->date() <= _position_ms + CYMO_DIAPO_PLAYER_PREFETCH_DURATION) {
				_next_media_player = _get_media_player(next_slide);
				if (_next_media_player && _next_media_player != current_media_player) {
					_next_media_player->initialise();
					_next_media_player->mute(_muted);					
					_select_adaptative_level(_next_media_player);
					_next_media_player->play();					
					_next_media_player->set_position(0.0f);					
					emit preparing(next_slide);
				}				
			}
		}
		else if (_next_media_player != current_media_player) //update regularly because some media cannot play immediatly and needs a call to update to retry (eg. AdaptativeClip)
			_next_media_player->update(0.0f); 
	}
}

AdaptativeImageInterface *DiapoPlayer::get_adaptative_image_interface()
{
	return this;	
}

AdaptativeSoundInterface *DiapoPlayer::get_adaptative_sound_interface()
{
	return this;
}

DiapoSlide *DiapoPlayer::get_current_slide()
{
	return _cur_slide;
}

MediaFrame *DiapoPlayer::get_next_frame()
{
	DiapoMediaPlayer *_media_player = _get_media_player(_cur_slide);
	if (_media_player)
		return _media_player->get_next_frame();
	return NULL;
}

MediaSound16 *DiapoPlayer::get_next_sound()
{
	DiapoMediaPlayer *_media_player = _get_media_player(_cur_slide);
	if (_media_player)
		return _media_player->get_next_sound();
	return NULL;
}

void DiapoPlayer::release_frame(MediaFrame *frame)
{
	frame->_release();
}

void DiapoPlayer::release_sound(MediaSound16 *sound)
{
	sound->_release();
}

AdaptativeImageInterface *DiapoPlayer::_get_image_interface()
{
	DiapoMediaPlayer *_media_player = _get_media_player(_cur_slide);
	if (_media_player)
		return _media_player->get_adaptative_image_interface();
	return NULL;
}

AdaptativeSoundInterface *DiapoPlayer::_get_sound_interface()
{
	DiapoMediaPlayer *_media_player = _get_media_player(_cur_slide);
	if (_media_player)
		return _media_player->get_adaptative_sound_interface();
	return NULL;
}

const AdaptativeImageInterface *DiapoPlayer::_get_image_interface() const
{
	DiapoMediaPlayer *_media_player = const_cast<DiapoMediaPlayer *>(_get_media_player(_cur_slide));
	if (_media_player)
		return _media_player->get_adaptative_image_interface();
	return NULL;
}

const AdaptativeSoundInterface *DiapoPlayer::_get_sound_interface() const
{
	DiapoMediaPlayer *_media_player = const_cast<DiapoMediaPlayer *>(_get_media_player(_cur_slide));
	if (_media_player)
		return _media_player->get_adaptative_sound_interface();
	return NULL;
}

int DiapoPlayer::get_image_level_count() const
{
	const AdaptativeImageInterface *aii = _get_image_interface();
	if (aii)
		return aii->get_image_level_count();
	return 0;
}

int DiapoPlayer::get_image_level() const
{
	const AdaptativeImageInterface *aii = _get_image_interface();
	if (aii)
		return aii->get_image_level();
	return 0;
}

QSize DiapoPlayer::get_image_level_size(int level) const
{
	const AdaptativeImageInterface *aii = _get_image_interface();
	if (aii)
		return aii->get_image_level_size(level);
	return QSize();
}

int DiapoPlayer::get_image_level_weight(int level) const
{
	const AdaptativeImageInterface *aii = _get_image_interface();
	if (aii)
		return aii->get_image_level_weight(level);
	return 0;
}

void DiapoPlayer::select_image_level(int level)
{
	AdaptativeImageInterface *aii = _get_image_interface();
	if (aii) {
		_last_image_weight = aii->get_image_level_weight(level);
		_last_image_size = aii->get_image_level_size(level);
		aii->select_image_level(level);		
	}
}

int DiapoPlayer::get_sound_level_count() const
{
	const AdaptativeSoundInterface *asi = _get_sound_interface();
	if (asi)
		return asi->get_sound_level_count();
	return 0;
}

int DiapoPlayer::get_sound_level() const
{
	const AdaptativeSoundInterface *asi = _get_sound_interface();
	if (asi)
		return asi->get_sound_level();
	return 0;

}

int DiapoPlayer::get_sound_level_weight(int level) const
{
	const AdaptativeSoundInterface *asi = _get_sound_interface();
	if (asi)
		return asi->get_sound_level_weight(level);
	return 0;
}

void DiapoPlayer::select_sound_level(int level)
{
	AdaptativeSoundInterface *asi = _get_sound_interface();
	if (asi) {
		_last_sound_weight = asi->get_sound_level_weight(level);
		asi->select_sound_level(level);
	}
}

void DiapoPlayer::_select_adaptative_level(DiapoMediaPlayer *media_player)
{
	AdaptativeImageInterface *aii = media_player->get_adaptative_image_interface();
	if (aii) {//image
		int level = -1;		
		for (QSet<DiapoPlayerListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
			level = __max(level, (*it)->get_new_image_level());
		if (level >= 0) //use listener result
			level = __min(level, aii->get_image_level_count()-1);
		else { //keep coherency with last settings
			for (level = 0; level < aii->get_image_level_count(); level++)  {
				const QSize level_size = aii->get_image_level_size(level);
				if (aii->get_image_level_weight(level) > _last_image_weight || level_size.width() * level_size.height() > _last_image_size.width() * _last_image_size.height())
					break;
			}
			level = __max(0, level-1);
		}
		if (level != aii->get_image_level())
			aii->select_image_level(level);
	}
	AdaptativeSoundInterface *asi = media_player->get_adaptative_sound_interface();
	if (asi) { //sound
		int level = -1;
		for (QSet<DiapoPlayerListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
			level = __max(level, (*it)->get_new_sound_level());
		if (level >= 0) //use listener result
			level = __max(level, asi->get_sound_level_count()-1);
		else { //keep coherency with last settings
			for (level = 0; level < asi->get_sound_level_count(); level++) {
				if (asi->get_sound_level_weight(level) > _last_sound_weight)
					break;
			}
			level = __max(0, level-1);
		}
		if (level != asi->get_sound_level())
			asi->select_sound_level(level);
	}
}

void DiapoPlayer::add_listener(DiapoPlayerListener *listener)
{
	_listeners.insert(listener);
}

void DiapoPlayer::remove_listener(DiapoPlayerListener *listener)
{
	_listeners.remove(listener);
}