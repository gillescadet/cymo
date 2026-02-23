//Gilles Cadet (January 2010)

#ifndef CYMO_IMAGE_CODEC_H
#define CYMO_IMAGE_CODEC_H

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QSize>

namespace CYMO
{

	class MediaFrame;
	class MediaPool;

	//ImageDecoder
	class CYMO_CORE_API ImageDecoder
	{
	public:
		virtual MediaFrame *decode(MediaPool *pool, const QByteArray &image_data, int data_byte_count) = 0;
	};

	//ImageEncoder
	class CYMO_CORE_API ImageEncoder
	{
	public:
		virtual bool encode(MediaFrame *frame, QByteArray &image_data) = 0;
	};

	//ImageCodec
	class CYMO_CORE_API ImageCodec : public Singleton<ImageCodec>
	{
	public:
		MediaFrame *decode(MediaPool *pool, const QByteArray &image_data, int data_byte_count);
		bool encode(MediaFrame *frame, QByteArray &image_data);

	public:
		void register_decoder(ImageDecoder *decoder);
		void register_encoder(ImageEncoder *encoder);

	private:
		ImageCodec();
		virtual ~ImageCodec();

	private:
		ImageDecoder *_decoder;
		ImageEncoder *_encoder;

		friend class Singleton<ImageCodec>;
	};

}

#endif //CYMO_IMAGE_CODEC_H