//Gilles Cadet (August 2009)

#include "cymo_media_clip.h"
#include "cymo_media_manager.h"

#include <QtDebug>

using namespace CYMO;

//#define DEBUG_MEDIA_CLIP

//MediaClip

MediaClip::MediaClip(const QString &type_name, bool need_audio, bool need_video) : Job(MCS_NONE),
_type_name(type_name),
_need_audio(need_audio),
_need_video(need_video),
_buffer_duration(1.0f),
_saved_status(MCS_UNDEFINED),
_position(0.0f),
_manager(MediaManager::instance())
{
}

MediaClip::~MediaClip()
{
}

void MediaClip::set_status(MediaClipStatus new_status)
{
	if (new_status != _status) {
#ifdef DEBUG_MEDIA_CLIP
		qDebug() << "Media : " + qNum((int)this) + 
			", old status: " + qNum(_status) +
			", new status: " + qNum(new_status);
#endif
		_manager->_change_media_clip_status(this, new_status);
		switch(new_status) {
			case MCS_ERROR: emit error(); break;
			case MCS_INITIALISING: emit initializing(); break;
			case MCS_STOPPED: emit stopped(); break;
			case MCS_PAUSED: emit paused(); break;
			case MCS_PLAYING: emit playing(); break;
			case MCS_FLUSHING: emit flushing(); break;
			case MCS_SEEKING: emit seeking(); break;
		}
	}
}

void MediaClip::set_position(float position)
{
	if (_position != position) {
		_position = position;
		emit position_updated();
	}
}

void MediaClip::save_status()
{
	//Q_ASSERT_X(_saved_status == MCS_UNDEFINED, "MediaClip::save_status", "bad status");
	_saved_status = status();
}

void MediaClip::restore_status()
{
	if (_saved_status != MCS_UNDEFINED) {
		set_status(_saved_status);
		_saved_status = MCS_UNDEFINED;
	}
}

QString MediaClip::status_string() const
{
	switch(_status)
	{
	case MCS_NONE: return "Node";
	case MCS_ERROR: return "Error";
	case MCS_INITIALISING: return "Initialising";
	case MCS_STOPPED: return "Stopped";
	case MCS_PLAYING: return "Playing";
	case MCS_PAUSED: return "Paused";
	case MCS_FLUSHING: return "Flushing";
	case MCS_SEEKING: return "Seeking";
	case MCS_UNDEFINED: return "Undefined";
	};
	return "Unkown";
}

bool MediaClip::do_one_loop(JobThread *job_thread)
{
	bool busy = false;
	switch (_status) 
	{
	case MCS_INITIALISING: 
		process_initialisation();
		break;			
	case MCS_PLAYING:		
		busy = process(_manager->get_thread_media_pool(job_thread));
		break;
	case MCS_SEEKING:
		process_seek();
		break;
	}
	return busy;
}