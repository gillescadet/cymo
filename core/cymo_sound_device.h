//Gilles Cadet (August 2009)

#ifndef CYMO_SOUND_DEVICE_H
#define CYMO_SOUND_DEVICE_H

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QVector>
#include <QStringList>

namespace CYMO
{

	class SoundCapture;
	class SoundPlayer;
	class SoundDeviceData;

	//SoundDevice
	class CYMO_CORE_API SoundDevice : public Singleton<SoundDevice>
	{
	public:
		SoundDevice();
		virtual ~SoundDevice();

	public:
		void close_audio_device();
		void *context();
		SoundCapture *create_sound_capture(const QString &capture_device = "");
		SoundPlayer *create_sound_player(bool ignore_device_volume = false);
		void destroy_sound_capture(SoundCapture *capture);
		void destroy_sound_player(SoundPlayer *player);
		QStringList get_audio_device_list();
		QStringList get_capture_device_list();
		bool init_audio_device(const QString &deviceName = "");		
		void lower();
		void mute();
		void unmute();
		bool muted() const;
		int sound_capture_count();
		int sound_player_count();
		SoundCapture *sound_capture(int i);
		SoundPlayer *sound_player(int i);

	private:
		void _set_volume(float volume);

	private:
		SoundDeviceData *_d;
		float _device_volume;
	};

}

#endif //CYMO_SOUND_DEVICE_H