//Gilles Cadet (January 2010)

#include "cymo_diapo_screen.h"

#include "cymo_asynchronous_stream_loader.h"
#include "cymo_data_stream.h"
#include "cymo_diapo.h"
#include "cymo_diapo_manager.h"
#include "cymo_diapo_media_node.h"
#include "cymo_diapo_player.h"
#include "cymo_diapo_player_manager.h"
#include "cymo_diapo_player_ressource.h"
#include "cymo_diapo_sequence_node.h"
#include "cymo_diapo_slide.h"
#include "cymo_media.h"
#include "cymo_net_stream_manager.h"
#include "cymo_net_stream_pack.h"
#include "cymo_ogre_dynamic_texture.h"
#include "cymo_screen_service_interface.h"
#include "cymo_sound_device.h"
#include "cymo_sound_player.h"
#include "cymo_world.h"

#include <QEvent>
#include <QKeyEvent>
#include <QPainter>

#include <QtDebug>

using namespace CYMO;

//DiapoScreen

DiapoScreen::DiapoScreen(const QString &name, Ogre::Entity *entity, const Archive *archive) : Screen(name, entity, true),
_diapo(NULL),
_diapo_player(NULL),
_player_ressource(NULL),
_stream_loader(NULL),
_sp(NULL),
_last_texture(NULL),
_volume(0.0f),
_information_state(0),
_information_time(-1)
{
	_pack = NetStreamManager::instance()->create_stream_pack();
	for (int i = 0; i < archive->get_item_count(); i++) {
		ArchiveItem *archive_item = archive->get_item(i);
		if (archive_item->mime() == "xml/diapo") { //stop when the first diapo is found
			DataStream *stream = NetStreamManager::instance()->get_stream(_pack, archive_item->url());
			if (stream) {
				_stream_loader = new AsynchronousStreamLoader(stream);
				_stream_loader->start_load();
			}
			break;
		}
	}
}

DiapoScreen::~DiapoScreen()
{
	if (_sp)
		SoundDevice::instance()->destroy_sound_player(_sp);
	if (_stream_loader)
		delete _stream_loader;
	if (_diapo_player)
		DiapoPlayerManager::instance()->destroy_player(_diapo_player);
	if (_player_ressource)
		DiapoPlayerManager::instance()->destroy_player_ressource(_player_ressource);
	if (_diapo)
		DiapoManager::instance()->destroy_diapo(_diapo);
	NetStreamManager::instance()->destroy_stream_pack(_pack);
}

AdaptativeImageInterface *DiapoScreen::get_adaptative_image_interface()
{
	if (!_diapo_player)
		return NULL;
	return _diapo_player->get_adaptative_image_interface();
}

AdaptativeSoundInterface *DiapoScreen::get_adaptative_sound_interface()
{
	if (!_diapo_player)
		return NULL;
	return _diapo_player->get_adaptative_sound_interface();
}

void DiapoScreen::volume(float volume)
{
	_volume = volume;
	_volume = __min(_volume, 1.0f);
	_volume = __max(_volume, 0.0f);
	if (!_diapo_player)
		return;	
	_diapo_player->mute(_volume == 0.0f);	
	if (_sp)
		_sp->set_volume(_volume);
}

float DiapoScreen::volume()
{
	return _volume;
}

void DiapoScreen::play()
{
	if (!_diapo_player)
		return;
	_diapo_player->play();
}

void DiapoScreen::stop()
{
	if (!_diapo_player)
		return;
	_diapo_player->stop();
}

void DiapoScreen::_show_information_state()
{
	if (_diapo_player) {
		if (_information_time < 0 || _information_time > 2) 
			_information_state = 0;					
		switch (_information_state) 
		{
		case 0:
			World::instance()->show_message(_diapo->get_title(), WMT_PLAYER);
			_information_time = 0;
			break;
		case 1:
			DiapoSlide *slide = _diapo_player->get_current_slide();
			bool no_next_slide = false;
			if (slide) {
				DiapoSlide *next_slide = _diapo->get_next_slide(slide);
				if (next_slide) {
					const int new_time = (next_slide->date() * 0.001f) - _diapo_player->position();
					if (new_time > 1) {
						const QString message = "Prochaine diapositive dans " + qNum(new_time) + " secondes";
						World::instance()->show_message(message, WMT_PLAYER);									
					}
					_information_time = -1;
				}
				else
					no_next_slide = true;
			}
			else
				no_next_slide = true;
			if (no_next_slide) {
				World::instance()->show_message("Unique diapositive", WMT_PLAYER);
				_information_time = -1;
			}
			break;
		}
	}
}

bool DiapoScreen::event(QEvent* event)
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
#if 0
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
				default:
					qDebug() << "[DiapoScreen::event] unknwon key " + qNum(key->key());
				}
				if (_diapo_player) {
					if (index >= 0) {
						if (_key_mode == "audio") {
							_diapo_player->select_sound_level(index);
							qDebug() << "[DiapoScreen::event] select sound level " + qNum(index);
						}
						if (_key_mode == "video") {
							_diapo_player->select_image_level(index);
							qDebug() << "[DiapoScreen::event] select image level " + qNum(index);
						}
					}
					else
						qDebug() << "[DiapoScreen::event] key mode " + _key_mode;
				}
#endif
				break;
			}
		case QEvent::MouseButtonPress:
			{
#if 0
				QMouseEvent *mouse_event = reinterpret_cast<QMouseEvent *>(event);
				if (_diapo_player && mouse_event->button() == Qt::RightButton) {
					switch (_diapo_player->status()) 
					{
					case DPS_STOPPED:
						_diapo_player->play(); 
						qDebug() << "[DiapoScreen::event] play";
						break;
					case DPS_PLAYING: 
						_diapo_player->stop(); 
						qDebug() << "[DiapoScreen::event] stop";
						break;
					}
				}
#endif
				return QObject::event(event);
			}
		case QEvent::MouseButtonDblClick:
			{
#if 0
				_information_time = -1;
				_show_information_state();
#endif
				break;
			}
		case QEvent::MouseButtonRelease:				
		case QEvent::MouseMove:
			{
				break;
			}
	}
	event->accept();
	return QObject::event(event);
}

void DiapoScreen::_create_player(const QByteArray &diapo_content)
{		
	_player_ressource = DiapoPlayerManager::instance()->create_player_ressource();
	_diapo = DiapoManager::instance()->load_diapo(diapo_content, _player_ressource);
	if (_diapo) {				
		_diapo_player = DiapoPlayerManager::instance()->create_player();	
		_diapo_player->initialise(_diapo, _player_ressource);
		_diapo_player->add_listener(this);
		if (_diapo->has_audio()) {
			_sp = SoundDevice::instance()->create_sound_player();
			volume(_volume);
		}
	}
}

QString DiapoScreen::_slide_title(DiapoSlide *slide)
{
	QString media_text = "no slide";
	if (slide) {
		switch(slide->node()->type()) {
			case DSNT_MEDIA: 
				media_text = static_cast<DiapoMediaNode *>(slide->node())->ressource();
				break;
			case DSNT_TRANSITION: 
				media_text = "transition";
				break;
			default: 
				media_text = "unknown";
				break;
		}
	}
	return media_text;
}

QTime DiapoScreen::_ms_to_time(int position_ms)
{
	int ms = position_ms;
	const int h = ms / (60 * 60 * 1000);
	ms -= h * 60 * 60 * 1000;
	const int m = ms / (60 * 1000);
	ms -= m * 60 * 1000;
	const int s = ms / 1000;
	ms -= s * 1000;
	return QTime(h, m, s, ms);
}

QString DiapoScreen::_slide_to_text(DiapoSlide *slide)
{	
	return _slide_title(slide) += ": " + _ms_to_time(_diapo_player->position() * 1000).toString("ss.zzz");
}

void DiapoScreen::update(float delta_time)
{
	if (_information_time >= 0) {
		_information_time += delta_time;
		if (_information_time >= 2) {
			_information_time = 0.0f;
			_information_state++;
			_show_information_state();
		}
	}
	if (!_diapo && _stream_loader) { 
		if (_stream_loader->status() == ASLS_LOADING) //load diapo
			_stream_loader->process();
		if (_stream_loader->status() == ASLS_LOADED) { //create player
			_create_player(_stream_loader->data()); 
			_stream_loader->unload();
		}
	}
	if (!_diapo_player) //not ready
		return;
	_diapo_player->update(delta_time);
	while (1) {
		MediaSound16 *sound = _diapo_player->get_next_sound();
		if (!sound)
			break;
		//enqueue sound samples
		_sp->enqueue_and_play(*sound);
		_diapo_player->release_sound(sound);
	}
	MediaFrame *frame = _diapo_player->get_next_frame();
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
#if 0
		DiapoSlide *slide = _diapo_player->get_current_slide();
		QStringList lines; 
		lines.append(_slide_to_text(slide));
		DiapoSlide *next1 = _diapo_player->diapo()->get_next_slide(slide);
		//DiapoSlide *next2 = _diapo_player->diapo()->get_next_slide(next1);
		//DiapoSlide *next3 = _diapo_player->diapo()->get_next_slide(next2);
		lines.append("next: " + _slide_title(next1));
		//lines.append("next2: " + _slide_title(next2));
		//lines.append("next3: " + _slide_title(next3));
		for (KeyValueList::const_iterator it = _properties.begin(); it != _properties.end(); ++it)
			lines.append(it.key() + ": " + it.value());
		AdaptativeImageInterface *aii = get_adaptative_image_interface();
		if (aii) {
			const int image_level = aii->get_image_level();
			QSize s = aii->get_image_level_size(image_level);
			lines.append("image size: " + qNum(s.width()) + "x" + qNum(s.height()));
			lines.append("image weight: " + qNum(aii->get_image_level_weight(image_level)) + " kb/s");
		}
		QImage image(frame->image(), frame->image_size().width(), frame->image_size().height(), QImage::Format_ARGB32);
		QPainter painter;
		painter.begin(&image);	
		painter.setPen(Qt::red);
		QFont f;
		const int font_size = frame->image_size().height() / 10;
		f.setPixelSize(font_size);
		painter.setFont(f);		
		for (int i = 0; i < lines.size(); i++)
			painter.drawText(font_size, font_size + i * font_size * 1.2, lines[i]);
		painter.end();
#endif
		if (_properties.value("show_grid", "0").toInt()) {
			QImage image(frame->image(), frame->image_size().width(), frame->image_size().height(), QImage::Format_ARGB32);
			QPainter painter;
			painter.begin(&image);	
			painter.setPen(Qt::red);
			//draw hlines
			for (int i = 0; i < frame->image_size().height(); i += 16)
				painter.drawLine(0, i, frame->image_size().width(), i);
			//draw vlines
			for (int i = 0; i < frame->image_size().width(); i += 16)
				painter.drawLine(i, 0, i, frame->image_size().height());
			painter.end();
		}
		//update texture		
		OgreDynamicTexture *texture = select_texture(frame->image_size(), frame->transparent());
		texture->update(frame->image());
		_diapo_player->release_frame(frame);
	}
}

bool DiapoScreen::is_ready() const
{
	return _diapo_player != NULL;
}

bool DiapoScreen::has_audio()
{
	return _sp;
}

float DiapoScreen::get_position() const
{
	if (!_diapo_player)
		return 0.0f;
	return _diapo_player->position();
}

QString DiapoScreen::get_title() const
{
	if (_diapo)
		return _diapo->get_title();
	return name();
}

void DiapoScreen::set_position(float position)
{
	if (!_diapo_player)
		return;
	_diapo_player->set_position(position);
}

int DiapoScreen::get_new_image_level()
{
	return World::instance()->screen_service()->get_new_image_level(name());
}

int DiapoScreen::get_new_sound_level()
{
	return World::instance()->screen_service()->get_new_sound_level(name());
}