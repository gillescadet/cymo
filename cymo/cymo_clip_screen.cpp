//Gilles Cadet (October 2009)

#include "cymo_clip_screen.h"

#include "cymo_adaptative_clip.h"
#include "cymo_archive_manager.h"
#include "cymo_data_stream.h"
#include "cymo_float_event.h"
#include "cymo_adaptative_clip.h"
#include "cymo_media.h"
#include "cymo_media_clip.h"
#include "cymo_net_stream_manager.h"
#include "cymo_net_stream_pack.h"
#include "cymo_ogre_dynamic_texture.h"
#include "cymo_sound_device.h"
#include "cymo_sound_player.h"

#include <QKeyEvent>
#include <QPainter>

#define SCREEN_CLIP_TAG_IMAGE

using namespace CYMO;

//ClipScreen

ClipScreen::ClipScreen(const QString &name, Ogre::Entity *entity, float buffer_duration, Archive *archive) : Screen(name, entity),
_sp(NULL),
_last_texture(NULL),
_importance(0.0f),
_volume(0.0f)
{
	_pack = NetStreamManager::instance()->create_stream_pack();
	_adaptative_clip = new AdaptativeClip("SWITCH", buffer_duration);
	const int clip_duration = ArchiveManager::instance()->date_to_ms(archive->properties().value("duration", 0));
	for (int i = 0; i < _archive->get_item_count(); i++) {
		ArchiveItem *archive_item = _archive->get_item(i);
		const bool audio = archive_item->mime() == "Ogg Vorbis";
		const bool video = archive_item->mime() == "Ogg Theora";			
		if (audio || video) {			
			int byte_count;
			QSize image_size;
			DataStream *stream = NetStreamManager::instance()->get_stream(_pack, archive_item, byte_count, image_size);
			if (stream) {
				int kbps = 0;
				if (clip_duration)
					kbps = (byte_count>>7) / (clip_duration*0.001);
				_adaptative_clip->add_stream(stream, audio, video, kbps, image_size);
				if (audio && !_sp) { //create sound player
					_sp = SoundDevice::instance()->create_sound_player();
					_sp->set_volume(_volume);
					connect(_adaptative_clip->main_clip(), SIGNAL(playing()), _sp, SLOT(play()));
					connect(_adaptative_clip->main_clip(), SIGNAL(paused()), _sp, SLOT(pause()));
					connect(_adaptative_clip->main_clip(), SIGNAL(stopped()), _sp, SLOT(stop()));
				}
			}
		}
	}
}

ClipScreen::~ClipScreen()
{
	if (_sp)
		SoundDevice::instance()->destroy_sound_player(_sp);
	delete _adaptative_clip;
	NetStreamManager::instance()->destroy_stream_pack(_pack);
}

AdaptativeImageInterface *ClipScreen::get_adaptative_image_interface()
{
	return _adaptative_clip->get_adaptative_image_interface();
}
		
AdaptativeSoundInterface *ClipScreen::get_adaptative_sound_interface()
{
	return _adaptative_clip->get_adaptative_sound_interface();
}

void ClipScreen::volume(float volume)
{
	_volume = volume;
	_volume = __min(_volume, 1.0f);
	_volume = __max(_volume, 0.0f);
	_adaptative_clip->main_clip()->mute(_volume == 0.0f);	
	if (_sp)
		_sp->set_volume(_volume);
}

float ClipScreen::volume()
{
	return _volume;
}

void ClipScreen::play()
{
	_adaptative_clip->main_clip()->play();		
}

void ClipScreen::pause()
{
	_adaptative_clip->main_clip()->pause();
}

void ClipScreen::stop()
{
	_adaptative_clip->main_clip()->stop();
}

bool ClipScreen::event(QEvent* event)
{
	switch (event->type()) {
		case QEvent::FocusIn:
		case QEvent::FocusOut: 
			{
				break;
			}
		case QEvent::Enter:
		case QEvent::Leave:
			{
				break;
			}
		case QEvent::KeyPress: 
		case QEvent::KeyRelease: 
			{
				QKeyEvent *key = (QKeyEvent *)event;
				int index = -1;
				switch(key->key()) 
				{
				case Qt::Key_A: _key_mode = "audio"; break;
				case Qt::Key_V: _key_mode = "video"; break;
				case Qt::Key_0: index = 0; break;
				case Qt::Key_1: index = 1; break;
				case Qt::Key_2: index = 2; break;
				case Qt::Key_3: index = 3; break;
				case Qt::Key_4: index = 4; break;
				case Qt::Key_5: index = 5; break;
				case Qt::Key_6: index = 6; break;
				case Qt::Key_7: index = 7; break;
				case Qt::Key_8: index = 8; break;
				case Qt::Key_9: index = 9; break;
				}
				if (index >= 0) {
					if (_key_mode == "audio")
						_adaptative_clip->select_sound_level(index);
					if (_key_mode == "video")
						_adaptative_clip->select_image_level(index);
				}
				break;
			}
		case QEvent::MouseButtonPress:
			{
				QMouseEvent *mouse_event = reinterpret_cast<QMouseEvent *>(event);
				if (mouse_event->button() == Qt::RightButton) {
					switch (_adaptative_clip->main_clip()->status()) 
					{
					case MCS_STOPPED:
					case MCS_PAUSED:
						_adaptative_clip->main_clip()->play(); 
						break;
					case MCS_PLAYING: 
						_adaptative_clip->main_clip()->pause(); 
						break;
					}
				}
				break;
			}
		case QEvent::MouseButtonRelease:		
		case QEvent::MouseButtonDblClick:
		case QEvent::MouseMove:
			{
				break;
			}
		case QEvent::Wheel:
			{
				WheelFloatEvent *fev = reinterpret_cast<WheelFloatEvent *>(event);
				float pos = _adaptative_clip->main_clip()->position();
				pos += fev->delta() > 0 ? 1.0 : -1.0;
				if (pos < 0)
					pos = 0;
				_adaptative_clip->main_clip()->seek(pos);
				break;
			}
	}
	event->accept();
	return QObject::event(event);
}

void ClipScreen::update(float delta_time)
{
	_adaptative_clip->main_clip()->add_playback_time(delta_time);
	while (1) {
		MediaSound16 *sound = _adaptative_clip->main_clip()->get_next_sound();
		if (!sound)
			break;
		//enqueue sound samples
		_sp->enqueue_and_play(*sound);
		_adaptative_clip->main_clip()->release_sound(sound);
	}
	MediaFrame *frame = _adaptative_clip->main_clip()->get_next_frame();
	if (frame) { //update texture with frame
#ifdef SCREEN_CLIP_TAG_IMAGE
		//tag image
		QImage image(frame->image(), frame->image_size().width(), frame->image_size().height(), QImage::Format_ARGB32);
		QPainter painter;
		painter.begin(&image);		
		QFont f;
		f.setPixelSize(frame->image_size().height() / 5);
		painter.setFont(f);
#if 0
		QString tag =			
			_main_clip->status_string() + 
			", " + qNum(_main_clip->position(), 'f', 1)  + "s" + 
			", " + _key_mode + " mode" +
			", A" + qNum(_current_audio_index) + 
			" (" + qNum(get_audio_stream_kbs(_current_audio_index)) + "kb/s)" +
			", V" + qNum(_current_video_index) + 
			" " + qNum(frame->image_size().width()) + "x" + qNum(frame->image_size().height()) + 
			" (" + qNum(get_video_stream_kbs(_current_video_index)) + "kb/s)";
		painter.setPen(Qt::red);
		painter.drawText(QPointF(0, frame->image_size().height() / 2), tag);
#else
		const int image_level = _adaptative_clip->get_image_level();
		QString l1 =			
			"V" + qNum(image_level) + 
			" / " + qNum(frame->image_size().width()) + "x" + qNum(frame->image_size().height());
		QString l2 =			
			qNum(_adaptative_clip->get_image_level_weight(image_level)) + "kb/s";
		QString l3 =			
			"S" + QString::number(volume() * 100, 'f', 0) + "%";
		QColor pen_color(255, 0, 0);
		switch(image_level) 
		{
		case 0:  pen_color = QColor(0, 255, 0); break;
		case 1:  pen_color = QColor(0, 255, 128); break;
		case 2:  pen_color = QColor(0, 128, 255); break;
		case 3:  pen_color = QColor(0, 0, 255); break;
		case 4:  pen_color = QColor(128, 0, 255); break;
		case 5:  pen_color = QColor(255, 0, 128); break;
		case 6:  pen_color = QColor(255, 0, 0); break;
		}
		painter.setPen(pen_color);
		painter.drawText(QPointF(0, 1 * frame->image_size().height() / 4), l1);
		painter.drawText(QPointF(0, 2 * frame->image_size().height() / 4), l2);
		painter.drawText(QPointF(0, 3 * frame->image_size().height() / 4), l3);
#endif
		painter.end();
#endif
		//update texture		
		OgreDynamicTexture *texture = select_texture(frame->image_size(), false);
		texture->update(frame->image());
		_adaptative_clip->main_clip()->release_frame(frame);
	}
}