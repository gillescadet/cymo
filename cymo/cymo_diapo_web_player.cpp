//Gilles Cadet (January 2010)

#include "cymo_diapo_web_player.h"

#include "cymo_archive.h"
#include "cymo_asynchronous_stream_loader.h"
#include "cymo_data_stream.h"
#include "cymo_delegate_manager.h"
#include "cymo_media.h"
#include "cymo_media_manager.h"
#include "cymo_media_pool.h"
#include "cymo_net_stream_manager.h"
#include "cymo_net_stream_pack.h"
#include "cymo_web_page_delegate.h"

#include <QUrl>

using namespace CYMO;

//DiapoWebPlayer

DiapoWebPlayer::DiapoWebPlayer(Archive *archive, QSize web_page_size) : DiapoMediaPlayer(archive),
_web_page_delegate(NULL),
_stream_loader(NULL),
_web_page_size(web_page_size),
_playing(false)
{
	_pack = NetStreamManager::instance()->create_stream_pack();	
}

DiapoWebPlayer::~DiapoWebPlayer()
{
	stop();
	NetStreamManager::instance()->destroy_stream_pack(_pack);
}

MediaFrame *DiapoWebPlayer::get_next_frame()
{
	if (_web_page_delegate)
		return _web_page_delegate->get_next_frame();
	return NULL;
}

MediaSound16 *DiapoWebPlayer::get_next_sound()
{
	return NULL;
}

void DiapoWebPlayer::_initialise_load()
{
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
	if (_stream_loader) //...and start html load
		_stream_loader->start_load();
	else if (!_url.isEmpty()) //...or set the url
		_web_page_delegate->load_url(_url);
	else 
		_web_page_delegate->load_html("unvalid url");
}

void DiapoWebPlayer::_terminate_load()
{	
	if (_stream_loader) {
		_stream_loader->unload();
		delete _stream_loader;
		_stream_loader = NULL;
	}
}

void DiapoWebPlayer::_check_web_page()
{
	if (!_web_page_delegate)
		_web_page_delegate = DelegateManager::instance()->get_web_page(_web_page_size);
}

void DiapoWebPlayer::initialise()
{
	_check_web_page();
}

void DiapoWebPlayer::play()
{
	_check_web_page();
	if (!_playing) { //first call to play
		_initialise_load();
		_playing = true;
	}
	//else: second calls, nothing more to do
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
	if (_web_page_delegate) { //first call: release the delegate
		DelegateManager::instance()->release_web_page(_web_page_delegate);
		_web_page_delegate = NULL;
		if (_playing) {
			_terminate_load();
			_playing = false;
		}
	}
	//else: second calls, nothing more to do
}

void DiapoWebPlayer::update(float delta_time)
{
	if (_stream_loader) { //fixme: it is necessary to thread this file loading? Not until html files are quite small. Wait and see...
		if (_stream_loader->status() == ASLS_LOADING)
			_stream_loader->process();
		if (_stream_loader->status() == ASLS_LOADED) {
			_web_page_delegate->load_html(_stream_loader->data());
			_terminate_load();
		}
	}
	if (_web_page_delegate)
		_web_page_delegate->update(delta_time);
}

AdaptativeImageInterface *DiapoWebPlayer::get_adaptative_image_interface()
{
	return NULL;
}

AdaptativeSoundInterface *DiapoWebPlayer::get_adaptative_sound_interface()
{
	return NULL;
}

void DiapoWebPlayer::mute(bool muted)
{
}