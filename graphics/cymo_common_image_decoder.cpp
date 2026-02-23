//Gilles Cadet (January 2010)

//#define USE_OGRE

#ifdef USE_OGRE

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreDataStream.h"
#include "OgreImage.h"
//OGRE_BEGIN

#endif


#include "cymo_common_image_decoder.h"

#include "cymo_media.h"
#include "cymo_media_pool.h"

#include <QByteArray>
#include <QImage>
#include <QImageReader>
#include <QtDebug>

using namespace CYMO;

//CommonImageDecoder

CommonImageDecoder::CommonImageDecoder()
{
	//ImageCodec::instance()->register_decoder(this);
	QList<QByteArray> image_formats = QImageReader::supportedImageFormats();
	qDebug() << "[CommonImageDecoder::CommonImageDecoder] " + qNum(image_formats.size()) + " supported image formats:";
	for (int i = 0; i < image_formats.size(); i++)
		qDebug() << " - " + image_formats[i];
}

#ifdef USE_OGRE

MediaFrame *CommonImageDecoder::decode(MediaPool *pool, const QByteArray &image_data, int data_byte_count)
{
	Ogre::DataStreamPtr ds(OGRE_NEW Ogre::MemoryDataStream(image_data.data(), data_byte_count, false));
	Ogre::Image image;
	image.load(ds, "jpeg");
	if (!image.getData() || !image.getSize())
		return NULL;
	MediaFrame *frame = pool->get_frame(QSize(image.getWidth(), image.getHeight()));
	memcpy(frame->image(), image.getData(), image.getSize());
	return frame;
}

#else

MediaFrame *CommonImageDecoder::decode(MediaPool *pool, const QByteArray &image_data, int data_byte_count)
{
	QImage image;
	if (!image.loadFromData((const unsigned char *)image_data.data(), data_byte_count))
		return NULL;
	MediaFrame *frame = pool->get_frame(image.size());
	memcpy(frame->image(), image.bits(), image.byteCount());
	return frame;
}

#endif
