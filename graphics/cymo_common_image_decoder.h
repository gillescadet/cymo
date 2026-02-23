//Gilles Cadet (January 2010)

#ifndef CYMO_COMMON_IMAGE_DECODER_H
#define CYMO_COMMON_IMAGE_DECODER_H

#include "cymo_graphics.h"

#include "cymo_image_codec.h"

class QByteArray;

namespace CYMO
{

	class MediaFrame;
	class MediaPool;

	//CommonImageDecoder
	class CYMO_GRAPHICS_API CommonImageDecoder : public ImageDecoder
	{
	public:
		CommonImageDecoder();

	public:
		MediaFrame *decode(MediaPool *pool, const QByteArray &image_data, int data_byte_count);
	};

}

#endif //CYMO_COMMON_IMGE_DECODER_H