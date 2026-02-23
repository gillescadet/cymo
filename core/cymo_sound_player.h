//Gilles Cadet (August 2009)

#ifndef CYMO_SOUND_PLAYER_H
#define CYMO_SOUND_PLAYER_H

#include "cymo_core.h"

#include <QObject>
#include <QQueue>

namespace CYMO
{

	class SoundPlayerData;
	class MediaSound16;	

	//SoundPlayer
	class CYMO_CORE_API SoundPlayer : public QObject
	{
		
		Q_OBJECT	

	public slots:
		void play();		
		void pause();				
		void stop();

	public:		
		float duration();
		void enqueue_and_play(const MediaSound16 &sound);		
		float position();
		int process();
		void set_history(QQueue<size_t> *history);
		void set_volume(float vol);		
		float volume();

	private:
		SoundPlayer(bool ignore_device_volume);
		virtual ~SoundPlayer();

	private:
		void _set_device_volume(float device_volume);
		void _update();

	private:
		SoundPlayerData *_d;
		bool _ignore_device_volume;
		float _device_volume;
		float _volume;
		QQueue<size_t> *_history;

		friend class SoundDevice;
		friend class SoundDeviceData;

	};

}

#endif //CYMO_SOUND_PLAYER_H