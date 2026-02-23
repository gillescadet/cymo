//Gilles Cadet (August 2009)

#ifndef CYMO_SOUND_DEVICE_PRIVATE_H
#define CYMO_SOUND_DEVICE_PRIVATE_H

#include "cymo_core.h"

#define CheckError(error, description) check((error), (description), __FUNCTION__)

#include <QObject>
#include <QStringList>
#include <QVector>

#if defined(Q_OS_WIN)

#include "al.h"
#include "alc.h"

#else

#include "AL/al.h"
#include "AL/alc.h"

#endif

namespace CYMO
{

	class SoundCapture;
	class SoundPlayer;

	//SoundDeviceData
	class SoundDeviceData : public QObject
	{

		Q_OBJECT

	public:
		SoundDeviceData();

	public:
		void fill_audio_devices();
		void fill_capture_devices();
		QString get_error_description(const ALenum error);
		void check(const ALenum error, const char *description, const char *source);
		bool init_audio_device(const QString &deviceName = "");
		void close_audio_device();

	public:
		//OpenAL
		ALCdevice_struct *device;
		ALCcontext_struct *context;
		QStringList audio_devices;
		QStringList capture_devices;
		QVector<SoundCapture *> captures;
		QVector<SoundPlayer *> players;
	};

}


#endif //CYMO_SOUND_DEVICE_PRIVATE_H