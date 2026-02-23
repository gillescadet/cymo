//Gilles Cadet (August 2009)

#include "cymo_ogg_clip.h"
#include "cymo_ogg_clip_impl.h"
#include "cymo_data_stream.h"
#include "cymo_media.h"

#include <math.h>

#include <QtDebug>
#include <QDomDocument>
#include <QFile>
#include <QXmlStreamWriter>

#define CYMO_OGG_CLIP_SEEK_TABLE_VERSION	"1.0.1"
//#define DEBUG_OGG_CLIP

using namespace CYMO;

//OggClip
	
OggClip::OggClip(const QString &type_name, bool need_audio, bool need_video) : MediaClip(type_name, need_audio, need_video),
_d(0)
{
}

OggClip::~OggClip()
{	
	stop();		
	clear();
}

void OggClip::flush()
{
	if (status() & (NOT_READY_STATUS | MCS_SEEKING)) return;
	set_status(MCS_FLUSHING);
}

void OggClip::pause()
{
	if (status() & (NOT_READY_STATUS | MCS_SEEKING)) return;
	set_status(MCS_PAUSED);
	_d->has_theora &= 3; //reset buffer status
	_d->has_vorbis &= 3; //reset buffer status
}

void OggClip::play()
{
	if (status() & (NOT_READY_STATUS | MCS_SEEKING)) return;
	set_status(MCS_PLAYING);	
}

void OggClip::stop()
{
	if (status() & NOT_READY_STATUS) return;
	set_status(MCS_STOPPED);
	seek(0.0f);
}

void OggClip::seek(float position)
{
	if (status() & (NOT_READY_STATUS | MCS_SEEKING)) return;
	if (fabs(this->position() - position) < 0.001f) return;
	if (position < 0.015) { //avoid asynchronous call to process seek at start position
		_d->seek0(position);
		set_position(_d->_playback_offset);
		return;
	}
	save_status();
	//if (status() != MCS_SEEKING)
	//	save_status();
	//set_status(MCS_PAUSED);
	set_status(MCS_STOPPED);
	_d->init_seek(position);
	set_status(MCS_SEEKING);
}

float OggClip::duration()
{
	return _d->duration();
}

bool OggClip::has_audio() const
{
	return _d ? _d->has_vorbis : false;
}

bool OggClip::has_video() const
{
	return _d ? _d->has_theora : false;
}

float OggClip::position()
{
	return _d ? _d->playback_time() : 0.0f;
}

bool OggClip::process(MediaPool *media_pool)
{
	if (!_d)
		return false;
	bool end_reached;
	bool busy = _d->process(media_pool, end_reached);
	if (end_reached)
		set_status(MCS_FLUSHING);
	return busy;
}

void OggClip::process_initialisation()
{
	if (!_d) {
		set_status(MCS_ERROR);
		return;
	}
	const int process_code = _d->process_read_headers();
	if (process_code < 0) { //error
		set_status(MCS_ERROR);
		return;
	}
	else if (process_code == 0) //need data
		return;
	if (_d->has_theora) 
		_d->init_theora();
	if (_d->has_vorbis) 
		_d->init_vorbis();
	set_status(MCS_STOPPED);
}

void OggClip::process_seek()
{
	if (!_d->process_seek())
		return;
	_d->finalize_seek();
	set_position(_d->_playback_offset);
	restore_status();
	return;	
}

void OggClip::get_stats(OggClipStats &stats)
{
	if (!_d) return;
	stats.status = status();
	_d->get_stats(stats);
}

void OggClip::initialise(DataStream *stream, float buffer_duration, int audio_frame_size)
{		
	if (!(status() & NOT_READY_STATUS)) return;
	clear();
	if (!stream->open()) {
		set_status(MCS_ERROR);
		return;
	}
	_stream = stream;	
	_buffer_duration = buffer_duration;
	if (!_d) 
		_d = new OggClipImpl(_need_audio, _need_video, stream, buffer_duration, audio_frame_size);	
	_d->init_headers();		
	set_status(MCS_INITIALISING);
}

void OggClip::clear()
{
	set_status(MCS_NONE);
	if (_d) {
		if (_d->has_theora) _d->clear_theora();
		if (_d->has_vorbis) _d->clear_vorbis();
		_d->clear_headers();
		delete _d;
		_d = NULL;
	}
}

void OggClip::add_playback_time(float elapsed_time)
{
	if (status() & NOT_READY_STATUS) return;
	if (!_d->playback_ready() || elapsed_time <= 0.0f) return; 
	_d->_playback_time += elapsed_time;
	set_position(_d->playback_time());
	//qDebug("Playback time: real " + qNum(_d->real_time.elapsed() * 0.001) + "s, forced " + qNum(_d->playback_time));
}

bool OggClip::playback_ready() const
{
	return _d->playback_ready();
}

float OggClip::last_buffered_position()
{
	return _d->last_buffered_position();
}

void OggClip::set_playback_time(float playback_time)
{
	if (status() & NOT_READY_STATUS) return;
	//if (playback_time > _d->_playback_time) {
	//	_d->_playback_time = playback_time;
	//	set_position(_d->playback_time());
	//	//qDebug("Playback time: real " + qNum(_d->real_time.elapsed() * 0.001) + "s, forced " + qNum(_d->playback_time));
	//}
	if (playback_time > position()) {
		_d->_playback_time = playback_time - _d->_playback_offset;
		set_position(_d->playback_time());
		//qDebug("Playback time: real " + qNum(_d->real_time.elapsed() * 0.001) + "s, forced " + qNum(_d->playback_time));
	}
}

MediaSound16 *OggClip::get_next_sound(float tmin, float tmax)
{
	if (!_d->playback_ready()) 
		return NULL;
	//if ((status() == MCS_PLAYING && _d->vorbis_buffer_filled) || status() == MCS_FLUSHING) {
	if (status() & (MCS_PLAYING | MCS_FLUSHING)) {
		QMutexLocker l(&_d->mutex);
		while (!_d->decoded_sounds.isEmpty()) {			
			//_d->vorbis_started();
			MediaSound16 *s = _d->decoded_sounds.head();
			if (s->position() > _d->playback_time() + tmax) 
				return NULL; //it's too early			
			_d->decoded_sounds.dequeue();
			_d->update_vorbis_buffer_duration();
			if (s->position() + s->duration() < _d->playback_time() + tmin) 
				s->_release(); //drop: it's too late
			else 
				return s; //return: it's ok
		}
	}
	if ((status() & MCS_FLUSHING) && _d->are_buffers_empty())
		stop();
	return NULL;
}

MediaFrame *OggClip::get_next_frame(float tmin, float tmax)
{
	if (!_d->playback_ready())
		return NULL;
	//if ((status() == MCS_PLAYING && _d->theora_buffer_filled) || status() == MCS_FLUSHING) {
	if (status() & (MCS_PLAYING | MCS_FLUSHING)) {
		QMutexLocker l(&_d->mutex);
		while (!_d->decoded_frames.isEmpty()) {			
			//_d->theora_started();
			MediaFrame *f = _d->decoded_frames.head();
			if (f->position() > _d->playback_time() + tmax) 
				return NULL; //it's too early			
			_d->decoded_frames.dequeue();
			_d->update_theora_buffer_duration();
			if (f->position() < _d->playback_time() + tmin)
				f->_release(); //drop: it's too late
			else 
				return f; //return: it's ok
		}
	}
	if ((status() & MCS_FLUSHING) && _d->are_buffers_empty())
		stop();
	return NULL;
}

void OggClip::release_sound(MediaSound16 *sound)
{
	if (status() & NOT_READY_STATUS) return;
	sound->_release(); //reuse it
}

void OggClip::release_frame(MediaFrame *frame)
{
	if (status() & NOT_READY_STATUS) return;
	frame->_release(); //reuse it
}


void OggClip::build_seek_table()
{
	if (status() & (NOT_READY_STATUS | MCS_SEEKING)) return;
	set_status(MCS_STOPPED);
	save_status();
	_d->init_build_seek_table();
	set_status(MCS_SEEKING);
}

bool OggClip::load_seek_table(const QString &file_name)
{
	if (!(status() & (MCS_INITIALISING | MCS_STOPPED)))
		return false;
	//set_status(MCS_STOPPED);
	_d->clear_seek_table();
	QDomDocument doc("seek_table");
	QFile file(file_name);
	if (!file.open(QIODevice::ReadOnly | QFile::Text))
		return false;
	if (!doc.setContent(&file)) {
		file.close();
		return false;
	}
	file.close();
	QDomElement docElem = doc.documentElement();
	if (docElem.tagName() == "keys") {
		QDomNamedNodeMap doc_att = docElem.attributes();
		QDomNode doc_version = doc_att.namedItem("version");
		if (!doc_version.isNull() && doc_version.toAttr().value() == CYMO_OGG_CLIP_SEEK_TABLE_VERSION) { //check version
			QDomNode n = docElem.firstChild();
			while(!n.isNull()) {
				QDomElement e = n.toElement(); // try to convert the node to an element.
				if(!e.isNull() && e.tagName() == "key") {
					QDomNamedNodeMap att = e.attributes();
					QDomNode np = att.namedItem("pos");
					QDomNode nt = att.namedItem("time");
					if (!np.isNull() && !nt.isNull()) {
						QDomAttr ap = np.toAttr();
						QDomAttr at = nt.toAttr();
						const int pos = ap.value().toInt();
						const float time = at.value().toFloat();
						_d->add_seek_table_key(pos, time);
					}
				}
				n = n.nextSibling();
			}
		}
	}
	_d->mark_seek_table_ready();
	return _d->get_seek_table_count() > 0;
}

bool OggClip::save_seek_table(const QString &file_name)
{
	if (status() & (NOT_READY_STATUS | MCS_SEEKING)) 
		return false;
	set_status(MCS_STOPPED);
	QFile file(file_name);
	if (!file.open(QFile::WriteOnly | QFile::Text))
		return false;	
	QXmlStreamWriter stream(&file);
	stream.setAutoFormatting(true);
	stream.writeStartDocument(); {
		stream.writeStartElement("keys"); {
			stream.writeAttribute("version", CYMO_OGG_CLIP_SEEK_TABLE_VERSION);
			const int key_count = _d->get_seek_table_count();
			for (int i = 0; i < key_count; i++) {
				int pos;
				float time;
				_d->get_seek_table_key(i, pos, time);
				stream.writeStartElement("key"); {
					stream.writeAttribute("pos", qNum(pos));
					stream.writeAttribute("time", qNum(time));
				} stream.writeEndElement();
			}		
		} stream.writeEndElement();
	} stream.writeEndDocument();
	file.close();
	return true;
}

void OggClip::mute(bool mute)
{
	if (status() & NOT_READY_STATUS) 
		return;
	_d->mute(mute);
}

bool OggClip::muted() const
{
	if (status() & NOT_READY_STATUS || !has_audio()) 
		return true;
	return _d->muted();
}

AudioFormat OggClip::audio_format() const
{
	if (status() & NOT_READY_STATUS) 
		return AudioFormat();
	return _d->audio_format;
}

VideoFormat OggClip::video_format() const
{
	if (status() & NOT_READY_STATUS) 
		return VideoFormat();
	return _d->video_format;
}

void OggClip::set_duration(float duration)
{
	if (_d)
		_d->set_duration(duration);
}