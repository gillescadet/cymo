//Gilles Cadet (January 2010)

#include "cymo_image_codec.h"

using namespace CYMO;

//ImageManager

template<>
ImageCodec *Singleton<ImageCodec>::_instance = NULL;

ImageCodec::ImageCodec() :
_decoder(NULL),
_encoder(NULL)
{
}

ImageCodec::~ImageCodec()
{
}

MediaFrame *ImageCodec::decode(MediaPool *pool, const QByteArray &image_data, int data_byte_count)
{
	Q_ASSERT_X(_decoder, "ImageManager::decode", "no image decoder");
	return _decoder->decode(pool, image_data, data_byte_count);
}

bool ImageCodec::encode(MediaFrame *frame, QByteArray &image_data)
{
	Q_ASSERT_X(_encoder, "ImageManager::encode", "no image encoder");
	return _encoder->encode(frame, image_data);
}

void ImageCodec::register_decoder(ImageDecoder *decoder)
{
	_decoder = decoder;
}

void ImageCodec::register_encoder(ImageEncoder *encoder)
{
	_encoder = encoder;
}
