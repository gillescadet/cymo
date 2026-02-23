//Gilles Cadet (November 2009)

#ifndef CYMO_SOUND_CAPTURE_H
#define CYMO_SOUND_CAPTURE_H

#include "cymo_core.h"

#include <QMutex>
#include <QString>

namespace CYMO
{
	
	class MediaSound16;
	class SoundCaptureData;

	//SoundCapture
	class CYMO_CORE_API SoundCapture
	{
	public:
		bool capture(MediaSound16 *sound, int query_sample_count);
		size_t sample_pos() const { return _sound_pos; }
		void start(int rate, int channel_count, int sample_size, size_t first_position = 0);
		void stop();

	private:
		SoundCapture(const QString &capture_device = "");
		virtual ~SoundCapture();

	private:
		QMutex _mutex;
		SoundCaptureData *_d;
		QString _capture_device;				
		size_t _sound_pos;

		friend class SoundDevice;
	};

}

#endif //CYMO_SOUND_CAPTURE_H
