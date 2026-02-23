//Gilles Cadet (January 2010)

#include "cymo_common_image.h"

#include "cymo_data_stream.h"
#include "cymo_image_codec.h"
#include "cymo_media.h"
#include "cymo_media_manager.h"

#include <QtDebug>

using namespace CYMO;

//MediaImage
		
CommonImage::CommonImage(const QString &image_type) : MediaImage(image_type),
_stream(NULL),
_frame(NULL)
{
}

CommonImage::~CommonImage()
{
}

QSize CommonImage::image_size()
{
	if (status() == MIS_LOADED)
		return _image_size;
	return QSize();
}

void CommonImage::initialise(DataStream *stream)
{
	_stream = stream;
	if (!_stream->open()) {
		set_status(MIS_ERROR);
		qWarning() << "[CommonImage::initialise] unable to open " + stream->stream_name();
		return;
	}
	set_status(MIS_INITIALISED);
}

void CommonImage::load()
{
	if (_status == MIS_INITIALISED)
		set_status(MIS_LOADING);
}

void CommonImage::unload()
{
	if (_status & (MIS_LOADING | MIS_LOADED)) {
		_stream->reset();
		_image.clear();
		if (_frame) {
			_frame->_release();
			_frame = NULL;
		}		
		set_status(MIS_INITIALISED);
	}
}

MediaFrame *CommonImage::get_frame()
{
	if (_status == MIS_LOADED) {
		MediaFrame *f = _frame;
		_frame = NULL;
		return f;
	}
	return NULL;
}
	
void CommonImage::release_frame(MediaFrame *frame)
{
	frame->_release(); //reuse it
}

bool CommonImage::process_load(MediaPool *pool)
{
	bool busy = false;
	while (!_stream->eos()) { //read the file
		char buffer[4096];
		const int byte_count = _stream->read(buffer, 4096);
		if (!byte_count)
			break;
		busy = true;
		_image.append(buffer, byte_count);
	}
	if (_stream->eos()) { //decode the file
		_frame = ImageCodec::instance()->decode(pool, _image, _stream->size());
		_image.clear();
		if (!_frame || _frame->image_size().isEmpty()) {
			if (_frame) {
				_frame->_release();
				_frame = NULL;
			}
			set_status(MIS_ERROR);
			qWarning() << "[CommonImage::process_load] error while loading image " + _stream->stream_name();
		}
		else {
			_image_size = _frame->image_size();
			set_status(MIS_LOADED);
		}		
	}
	return busy;
}