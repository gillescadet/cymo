//Gilles Cadet (January 2010)

#ifndef CYMO_ADAPTATIVE_MEDIA_STREAMS_H
#define CYMO_ADAPTATIVE_MEDIA_STREAMS_H

#include "cymo_core.h"

#include "cymo_adaptative_media_layer.h"

#include <QSize>
#include <QVector>

namespace CYMO
{

	class DataStream;

	//AdaptativeStream
	struct CYMO_CORE_API AdaptativeStream
	{
	public:
		AdaptativeStream(DataStream *a_data_stream, int a_weight, QSize a_size) : data_stream(a_data_stream), weight(a_weight), size(a_size) {}

	public:
		DataStream *data_stream;
		int weight;
		QSize size;
	};

	//AdaptativeImageStreams
	class CYMO_CORE_API AdaptativeImageStreams : public AdaptativeImageInterface
	{
	public:
		AdaptativeImageStreams();
		virtual ~AdaptativeImageStreams();

	public: //overriden from AdaptativeImageInterface
		int get_image_level_count() const;
		QSize get_image_level_size(int level) const;
		int get_image_level_weight(int level) const;

	protected:	
		void add_image_stream(DataStream *stream, int weight, QSize size);
		DataStream *image_streams(int index);
		int image_stream_count() const;
	
	private:
		QVector<AdaptativeStream *> _image_streams;
	};

	//AdaptativeSoundStreams
	class CYMO_CORE_API AdaptativeSoundStreams : public AdaptativeSoundInterface
	{
	public:
		AdaptativeSoundStreams();
		virtual ~AdaptativeSoundStreams();

	public: //overriden from AdaptativeSoundInterface
		int get_sound_level_count() const;
		int get_sound_level_weight(int level) const;

	protected:	
		void add_sound_stream(DataStream *stream, int weight);
		DataStream *sound_streams(int index);
		int sound_stream_count() const;
	
	private:
		QVector<AdaptativeStream *> _sound_streams;
	};
}

#endif //CYMO_ADAPTATIVE_MEDIA