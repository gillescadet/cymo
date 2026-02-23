//Gilles Cadet (November 2009)

#ifndef CYMO_VIDEO_FORMAT_H
#define CYMO_VIDEO_FORMAT_H

#include "cymo_core.h"

#include <QSize>

namespace CYMO
{

	//VideoFormat
	class CYMO_CORE_API VideoFormat
	{
	public:
		VideoFormat() : _fps_numerator(0), _fps_denominator(0), _image_size(QSize()), _rate(0) 
		{
		}
		VideoFormat(int fps_numerator, int fps_denominator, QSize image_size) : 
		_fps_numerator(fps_numerator), _fps_denominator(fps_denominator), _image_size(image_size), _rate((float)fps_numerator / fps_denominator) 
		{
		}

	public:		
		int fps_numerator() const { return _fps_numerator; }
		int fps_denominator() const { return _fps_denominator; }
		bool is_null() const { return !_fps_numerator; }
		float rate() const { return _rate; }
		QSize image_size() const { return _image_size; }

	public:
		bool operator == (const VideoFormat &other) const 
		{
			return memcmp(this, &other, sizeof(VideoFormat)) == 0;
		}

	public:
		int _fps_numerator;
		int _fps_denominator;		
		QSize _image_size;
		float _rate;
	};

}

#endif //CYMO_VIDEO_FORMAT_H