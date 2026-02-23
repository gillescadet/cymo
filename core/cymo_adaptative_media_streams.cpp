//Gilles Cadet (January 2010)

#include "cymo_adaptative_media_streams.h"

#include "cymo_data_stream.h"

using namespace CYMO;

//AdaptativeImageStreams

AdaptativeImageStreams::AdaptativeImageStreams()
{
}

AdaptativeImageStreams::~AdaptativeImageStreams()
{
	for (int i = 0; i < _image_streams.size(); i++)
		delete _image_streams[i];
}

int AdaptativeImageStreams::get_image_level_count() const
{
	return _image_streams.size();
}

QSize AdaptativeImageStreams::get_image_level_size(int level) const
{
	if (level >= 0 && level < _image_streams.size())
		return _image_streams[level]->size;
	return QSize();
}

int AdaptativeImageStreams::get_image_level_weight(int level) const
{
	if (level >= 0 && level < _image_streams.size())
		return _image_streams[level]->data_stream->remote() ? _image_streams[level]->weight : 0;
	return 0;
}

void AdaptativeImageStreams::add_image_stream(DataStream *stream, int weight, QSize size)
{
	_image_streams.append(new AdaptativeStream(stream, weight, size));
}

DataStream *AdaptativeImageStreams::image_streams(int index)
{
	if (index >= 0 && index < _image_streams.size())
		return _image_streams[index]->data_stream;
	return NULL;
}

int AdaptativeImageStreams::image_stream_count() const
{
	return _image_streams.size();
}

//AdaptativeSoundStreams

AdaptativeSoundStreams::AdaptativeSoundStreams()
{
}

AdaptativeSoundStreams::~AdaptativeSoundStreams()
{
	for (int i = 0; i < _sound_streams.size(); i++)
		delete _sound_streams[i];
}

int AdaptativeSoundStreams::get_sound_level_count() const
{
	return _sound_streams.size();
}

int AdaptativeSoundStreams::get_sound_level_weight(int level) const
{
	if (level >= 0 && level < _sound_streams.size())
		return _sound_streams[level]->data_stream->remote() ? _sound_streams[level]->weight : 0;
	return 0;
}

void AdaptativeSoundStreams::add_sound_stream(DataStream *stream, int weight)
{
	_sound_streams.append(new AdaptativeStream(stream, weight, QSize()));
}

DataStream *AdaptativeSoundStreams::sound_streams(int index)
{
	if (index >= 0 && index < _sound_streams.size())
		return _sound_streams[index]->data_stream;
	return NULL;
}

int AdaptativeSoundStreams::sound_stream_count() const
{
	return _sound_streams.size();
}



