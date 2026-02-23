//Gilles Cadet (August 2009)

#ifndef CYMO_MEDIA_CLIP_H
#define CYMO_MEDIA_CLIP_H

#include "cymo_core.h"

#include "cymo_audio_format.h"
#include "cymo_job.h"
#include "cymo_video_format.h"

#include <QObject>
#include <QMutex>
#include <QSize>
#include <QStack>

namespace CYMO
{

	class DataStream;
	class MediaSound16;
	class MediaFrame;
	class MediaManager;
	class MediaPool;

	//MediaClipStatus
	enum CYMO_CORE_API MediaClipStatus
	{
		MCS_NONE =			1<<0,
		MCS_ERROR =			1<<1,
		MCS_INITIALISING =	1<<2,
		MCS_STOPPED =		1<<3,
		MCS_PLAYING =		1<<4,
		MCS_PAUSED =		1<<5,		
		MCS_FLUSHING =		1<<6,
		MCS_SEEKING =		1<<7,
		MCS_UNDEFINED =		0xFFFFFFFF
	};

	//MediaClip
	class CYMO_CORE_API MediaClip : public QObject, public Job
	{

		Q_OBJECT

	public slots:
		virtual void flush() = 0;
		virtual void pause() = 0;
		virtual void play() = 0;
		virtual void stop() = 0;
		virtual void seek(float position) = 0;

	public:
		virtual void add_playback_time(float elapsed_time) = 0;
		virtual float last_buffered_position() = 0;
		virtual float duration() = 0;	
		virtual AudioFormat audio_format() const = 0;
		virtual MediaFrame *get_next_frame(float tmin = -0.010f, float tmax = 0.005f) = 0;
		virtual MediaSound16 *get_next_sound(float tmin = 0.000f, float tmax = 0.250f) = 0;
		virtual VideoFormat video_format() const = 0;
		virtual bool has_audio() const { return false; }
		virtual bool has_video() const { return false; }				
		virtual void initialise(DataStream *stream, float buffer_duration, int audio_frame_size = 0) = 0;
		virtual bool is_schedulable() const { return _status & SCHEDULE_STATUS; }		
		virtual void mute(bool mute) = 0;
		virtual bool muted() const = 0;
		virtual bool playback_ready() const { return false; }
		virtual float position() = 0;
		virtual void release_frame(MediaFrame *frame) = 0;
		virtual void release_sound(MediaSound16 *sound) = 0;
		virtual void set_duration(float duration) = 0;
		virtual void set_playback_time(float playback_time) = 0;								

	public:
		//float buffer_duration() const { return _buffer_duration; }		
		bool is_playing() const { return _status & (MCS_PLAYING | MCS_FLUSHING); }		
		MediaClipStatus saved_status() const { return _saved_status; }
		MediaClipStatus status() const { return (MediaClipStatus)_status; }
		QString status_string() const;
		void save_status();
		void restore_status();
		const QString &type_name() const { return _type_name; }

	public:
		static const int DEAD_STATUS = MCS_NONE | MCS_ERROR;
		static const int NOT_READY_STATUS = DEAD_STATUS | MCS_INITIALISING;
		static const int SCHEDULE_STATUS = MCS_INITIALISING | MCS_PLAYING | MCS_PAUSED | MCS_SEEKING;
		
	signals:
		void error();
		void initializing();
		void flushing();
		void playing();
		void paused();
		void seeking();
		void stopped();
		void position_updated();

	protected:
		MediaClip(const QString &type_name, bool need_audio, bool need_video);
		virtual ~MediaClip() = 0;

	protected: //overriden from Job
		bool do_one_loop(JobThread *job_thread);
		
	protected:
		virtual void clear() = 0;
		virtual bool process(MediaPool *media_pool) = 0;
		virtual void process_initialisation() = 0;
		virtual void process_seek() = 0;

	protected:		
		const QString _type_name;
		const bool _need_audio;
		const bool _need_video;
		DataStream *_stream;
		float _buffer_duration;
		void set_status(MediaClipStatus new_status);
		void set_position(float position);

	private:		
		MediaClipStatus _saved_status;
		QStack<MediaClipStatus> _status_stack;
		float _position;
		MediaManager *_manager;
		QMutex _manager_mutex;		
		bool _processing;

		friend class MediaManager;
	};
};

#endif //CYMO_MEDIA_CLIP_H