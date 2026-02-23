//Gilles Cadet (August 2009)

#include "cymo_sound_device.h"
#include "cymo_sound_device_private.h"

#include "cymo_sound_capture.h"
#include "cymo_sound_player.h"

#include <QtDebug>

//Gilles Cadet (August 2009)
//TODO: to remove
static void qDebug(const QString &str) { qDebug(str.toAscii().data()); }
static void qCritical(const QString &str) { qDebug(str.toAscii().data()); }

using namespace CYMO;

//SoundDeviceData

SoundDeviceData::SoundDeviceData()
{
	device = 0;
	context = 0;
}

void SoundDeviceData::fill_audio_devices()
{
	const ALCchar* deviceList = alcGetString(NULL, ALC_DEVICE_SPECIFIER);
	while (*deviceList != '\0')
	{
		try
		{
			ALCdevice *device = alcOpenDevice(deviceList);

			if( device)
			{
				CheckError(alcGetError(device), "Unable to open device");
				// Device seems to be valid
				ALCcontext *context = alcCreateContext(device, NULL);
				CheckError(alcGetError(device), "Unable to create context");
				if(context)
				{
					// Context seems to be valid
					alcMakeContextCurrent(context);
					CheckError(alcGetError(device), "Unable to make context current");
					audio_devices.append(alcGetString(device, ALC_DEVICE_SPECIFIER));
					alcMakeContextCurrent(NULL);
					CheckError(alcGetError(device), "Unable to clear current context");
					alcDestroyContext(context);
					CheckError(alcGetError(device), "Unable to destroy context");
				}
				alcCloseDevice(device);
			}
			else{
				// There is a chance that because the device could not be
				// opened, the error flag was set, clear it.
				alcGetError(device);
			}
		}
		catch(...)
		{
			// Don't die here, we'll just skip this device.
		}
		deviceList += strlen(deviceList) + 1;
	}
}

void SoundDeviceData::fill_capture_devices() 
{
	//Check for Capture Extension support
	if (alcIsExtensionPresent(device, "ALC_EXT_CAPTURE") == AL_FALSE) {
		qWarning() << "Failed to detect Capture Extension";
		return;
	}
	// Get list of available Capture Devices
	const ALchar *pDeviceList = alcGetString(NULL, ALC_CAPTURE_DEVICE_SPECIFIER);
	if (pDeviceList) {
		qDebug() << "Available Capture Devices are:";
		while (*pDeviceList) {
			qDebug() << QString(pDeviceList);
			capture_devices.append(pDeviceList);
			pDeviceList += strlen(pDeviceList) + 1;
		}
	}
}


QString SoundDeviceData::get_error_description(const ALenum error)
{
	switch(error)
	{
	case AL_INVALID_VALUE:
		return QString("The value pointer given is not valid");
		break;
	case AL_INVALID_ENUM:
		return QString("The specified parameter is not valid");
		break;
	case AL_INVALID_NAME:
		return QString("The specified source name is not valid");
		break;
	case AL_INVALID_OPERATION:
		return QString("There is no current context");
		break;
	case AL_OUT_OF_MEMORY:
		return QString("The requested operation resulted in OpenAL running out of memory");
		break;
	default:
		return QString("Unknown Error");
		break;
	}
}

void SoundDeviceData::check(const ALenum error, const char *description, const char *source)
{
	if (error != AL_NO_ERROR) qCritical(QString(description)  + ": OpenAL Error: " + get_error_description(error));
}

bool SoundDeviceData::init_audio_device(const QString &deviceName)
{
	if (device) 
		return true;

	capture_devices.clear();

	int major_version, minor_version;

	alcGetIntegerv(NULL, ALC_MAJOR_VERSION, sizeof(major_version), &major_version);
	CheckError(alcGetError(NULL), "Failed to retrieve version info");
	alcGetIntegerv(NULL, ALC_MINOR_VERSION, sizeof(minor_version), &minor_version);
	CheckError(alcGetError(NULL), "Failed to retrieve version info");

	qDebug("OpenAL Version: " + qNum(major_version) + "." + qNum(major_version));

	bool deviceInList = false;
	if(major_version >= 1 && minor_version >= 1)
	{
		qDebug("Available Audio Devices: ");
		// List devices in log and see if the suggested device is in the list
		for (int i = 0; i < audio_devices.size(); i++)
			if (deviceName.compare(audio_devices[i], Qt::CaseInsensitive) == 0) {
				qDebug("Device suggested: " + audio_devices[i]);
				deviceInList = true;
			}
			else
				qDebug("#" + qNum(i+1) + " Device: " + audio_devices[i]);
	}

	// If the suggested device is in the list we use it, otherwise select the default device
	device = alcOpenDevice(deviceInList ? deviceName.toAscii().data() : NULL);
	if (!device) {
		qDebug("Failed to open audio device");
		return false;
	}

	qDebug("Choosing: " + QString(alcGetString(device, ALC_DEVICE_SPECIFIER)));

	// Create OpenAL Context
	context = alcCreateContext(device, NULL);
	CheckError(alcGetError(device), "Failed to create Context");
	if (!context) {
		alcCloseDevice(device);
		device = NULL;
		qDebug("Failed to create OpenAL Context");
		return false;
	}

	alcMakeContextCurrent(context);
	CheckError(alcGetError(device), "Failed to set current context");

	fill_capture_devices();

	return true;
}

void SoundDeviceData::close_audio_device()
{
	if (!device) return;
	// Release the OpenAL Context and the Audio device
	alcMakeContextCurrent(NULL);
	alcDestroyContext(context);
	alcCloseDevice(device);
	context = NULL;
	device = NULL;
}

//SoundDevice

template<>
SoundDevice *Singleton<SoundDevice>::_instance = NULL;

SoundDevice::SoundDevice() :
_d(new SoundDeviceData()),
_device_volume(1.0f)
{
	_d->fill_audio_devices();
}

SoundDevice::~SoundDevice()
{
	for (int i = 0; i < _d->players.size(); i++)
		delete _d->players[i];	
	for (int i = 0; i < _d->capture_devices.size(); i++)
		delete _d->captures[i];	
	_instance = NULL;
	delete _d;
}

QStringList SoundDevice::get_audio_device_list()  
{
	return _d->audio_devices;
}

QStringList SoundDevice::get_capture_device_list()
{
	_d->init_audio_device();
	return _d->capture_devices;
}

void *SoundDevice::context()
{
	return _d->context;
}

SoundPlayer *SoundDevice::create_sound_player(bool ignore_device_volume)
{
	if (!_d->init_audio_device()) 
		return NULL;
	SoundPlayer *player = new SoundPlayer(ignore_device_volume);
	_d->players.append(player);
	player->_set_device_volume(_device_volume);
	return player;
}

void SoundDevice::destroy_sound_player(SoundPlayer *player)
{
	int id = _d->players.indexOf(player);
	if (id >= 0) _d->players.remove(id);
	delete player;
}

bool SoundDevice::init_audio_device(const QString &deviceName)
{
	return _d->init_audio_device(deviceName);
}

void SoundDevice::close_audio_device()
{
	_d->close_audio_device();
}

int SoundDevice::sound_player_count()
{
	return _d->players.count();
}

SoundPlayer *SoundDevice::sound_player(int i)
{
	return _d->players[i];
}

SoundCapture *SoundDevice::create_sound_capture(const QString &capture_device)
{
	if (!_d->init_audio_device()) 
		return NULL;
	SoundCapture *capture;
	if (_d->capture_devices.indexOf(capture_device) >= 0)
		capture = new SoundCapture(capture_device);
	else
		capture = new SoundCapture();
	_d->captures.append(capture);
	return capture;
}

void SoundDevice::destroy_sound_capture(SoundCapture *capture)
{
	int id = _d->captures.indexOf(capture);
	if (id >= 0) 
		_d->captures.remove(id);
	delete capture;
}

int SoundDevice::sound_capture_count()
{
	return _d->captures.count();
}

SoundCapture *SoundDevice::sound_capture(int i)
{
	return _d->captures[i];
}

void SoundDevice::_set_volume(float volume)
{
	if (_device_volume == volume)
		return;
	for (int i = 0; i < _d->players.size(); i++)
		_d->players[i]->_set_device_volume(volume);
	_device_volume = volume;
}

void SoundDevice::lower()
{
	_set_volume(0.25f);
}

void SoundDevice::mute()
{
	_set_volume(0.0f);
}

void SoundDevice::unmute()
{
	_set_volume(1.0f);
}

bool SoundDevice::muted() const
{
	return _device_volume == 0.0f;
}