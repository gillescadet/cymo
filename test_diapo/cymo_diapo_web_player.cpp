//Gilles Cadet (January 2010)

#include "cymo_diapo_web_player.h"

#include "cymo_archive.h"
#include "cymo_asynchronous_stream_loader.h"
#include "cymo_data_stream.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_media.h"
#include "cymo_media_manager.h"
#include "cymo_media_pool.h"
#include "cymo_net_stream_manager.h"
#include "cymo_net_stream_pack.h"

#include <QImage>
#include <QPainter>
#include <QUrl>
#include <QWebFrame>

using namespace CYMO;

//DiapoWebPlayer

DiapoWebPlayer::DiapoWebPlayer(Archive *archive) : DiapoMediaPlayer(archive),
_repaint(false),
_web_page(NULL),
_stream_loader(NULL)
{
	_pack = NetStreamManager::instance()->create_stream_pack();
}

DiapoWebPlayer::~DiapoWebPlayer()
{
	if (_stream_loader)
		delete _stream_loader;
	if (_web_page)
		delete _web_page;
	NetStreamManager::instance()->destroy_stream_pack(_pack);
}

MediaFrame *DiapoWebPlayer::get_next_frame()
{
	if (!_repaint)
		return NULL;
	//const float coef_size = 0.25;
	const float coef_size = 1.0;
	QSize image_size = _web_page->viewportSize() * coef_size;
	MediaFrame *frame = MediaManager::instance()->get_global_media_pool()->get_frame(image_size);
	QImage image(frame->image(), image_size.width(), image_size.height(), QImage::Format_RGB32);
	QPainter painter(&image);	
	painter.setTransform(QTransform::fromScale(coef_size, coef_size));
	_web_page->mainFrame()->render(&painter);
	_repaint = false;
	return frame;
}

MediaSound16 *DiapoWebPlayer::get_next_sound()
{
	return NULL;
}

void DiapoWebPlayer::initialise()
{
	_check_web_page();
}

void DiapoWebPlayer::play()
{
	if (!_check_web_page())
		return;
	if (_stream_loader)
		_stream_loader->start_load();
	else if (!_url.isEmpty())
		_web_page->mainFrame()->setUrl(QUrl(_url));
}

float DiapoWebPlayer::position()
{
	return 0.0f;
}

void DiapoWebPlayer::set_position(float position)
{
}

void DiapoWebPlayer::stop()
{
	if (!_check_web_page())
		return;
}

void DiapoWebPlayer::update(float delta)
{
	if (_stream_loader) {
		if (_stream_loader->status() == ASLS_LOADING)
			_stream_loader->process();
		if (_stream_loader->status() == ASLS_LOADED) {
			_web_page->mainFrame()->setHtml(_stream_loader->data());
			_stream_loader->unload();
		}
	}
}

bool DiapoWebPlayer::_check_web_page()
{
	if (!_web_page) {
		_web_page = new QWebPage;
		_web_page->setViewportSize(QSize(800, 600));
		connect(_web_page, SIGNAL(repaintRequested(const QRect &)), this, SLOT(_on_repaintRequested(const QRect &)));
		ArchiveItem *archive_item = _archive->get_item(0);
		if (archive_item) {
			QUrl url(archive_item->url());
			if (archive_item->mime() == "url") 
				_url = archive_item->url();
			else { //local or remote file
				DataStream *stream = NetStreamManager::instance()->get_stream(_pack, archive_item->url());
				if (stream)
					_stream_loader = new AsynchronousStreamLoader(stream);
			}
		}
	}
	return true;
}

AdaptativeImageInterface *DiapoWebPlayer::get_adaptative_image_interface()
{
	return NULL;
}

AdaptativeSoundInterface *DiapoWebPlayer::get_adaptative_sound_interface()
{
	return NULL;
}

void DiapoWebPlayer::_on_repaintRequested(const QRect &rect)
{
	_repaint = true;
}

void DiapoWebPlayer::mute(bool muted)
{
}