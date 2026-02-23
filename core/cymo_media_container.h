//Gilles Cadet (September 2009)

#ifndef CYMO_MEDIA_CONTAINER_H
#define CYMO_MEDIA_CONTAINER_H

#include "cymo_core.h"

#include <QVector>

namespace CYMO
{

	class DataStream;

	//MediaContainerAudioFormat
	struct CYMO_CORE_API MediaContainerAudioFormat
	{
		void init(int arate, int achannel_count, int asample_size) { rate = arate; channel_count = achannel_count; sample_size = asample_size; }
		int rate;
		int channel_count;		
		int sample_size;		
	};

	//MediaContainerVideoFormat
	struct CYMO_CORE_API MediaContainerVideoFormat
	{
		void init(float arate, int aimage_width, int aimage_height) { rate = arate; image_width = aimage_width; image_height = aimage_height; }
		float rate;
		int image_width;
		int image_height;
	};

	//MediaContainerStreamType
	enum MediaContainerStreamType
	{
		MCST_AUDIO,
		MCST_VIDEO
	};

	//MediaContainerStream
	class MediaContainerStream
	{
	public:
		MediaContainerStream(const MediaContainerAudioFormat &audio_format) : _type(MCST_AUDIO), _audio_format(audio_format) {}
		MediaContainerStream(const MediaContainerVideoFormat &video_format) : _type(MCST_VIDEO), _video_format(video_format) {}

	public:
		const MediaContainerAudioFormat &audio_format() const { return _audio_format; }
		const MediaContainerVideoFormat &video_format() const { return _video_format; }

	private:
		MediaContainerStreamType _type;
		union
		{
			MediaContainerAudioFormat _audio_format;
			MediaContainerVideoFormat _video_format;
		};
	};

	//MediaContainerStreamType
	enum MediaContainerPacketType
	{
		MCPT_BEGIN,
		MCPT_DATA,
		MCPT_END
	};

	//MediaContainerPacketHeader
	struct MediaContainerPacketHeader
	{
	public:		
		void init(MediaContainerPacketType type, int stream_id, int is_key_frame, int start_time, int duration, int byte_count);

	public:
		int type() const;
		int stream_id() const;
		int is_key_frame() const;
		int start_time() const;
		int duration() const;
		int byte_count() const;

	private:
		int _data1;
		int _data2;
	};

	//MediaContainer
	class MediaContainer
	{
	public:
		virtual int duration() = 0;
		virtual bool initialise(DataStream *data_stream) = 0;
		virtual void *get_packet(int stream_id, int rank) = 0;
		virtual int get_packet_rank(int stream_id, float t) = 0;

	protected:
		MediaContainer() {}
		virtual ~MediaContainer() {};

	protected:
		QVector<MediaContainerStream> _streams;
		QVector<MediaContainerPacketHeader> _packet_headers;
	};

}

#endif //CYMO_MEDIA_CONTAINER_H