//Gilles Cadet (January 2010)

#ifndef CYMO_MEDIA_IMAGE_H
#define CYMO_MEDIA_IMAGE_H

#include "cymo_core.h"
#include "cymo_job.h"

#include <QSize>
#include <QString>

namespace CYMO
{

	class DataStream;
	class MediaFrame;
	class MediaManager;
	class MediaPool;

	//MediaImageStatus
	enum CYMO_CORE_API MediaImageStatus
	{
		MIS_NONE =			1<<0,
		MIS_ERROR =			1<<1,
		MIS_INITIALISED =	1<<2,
		MIS_LOADING =		1<<3,
		MIS_LOADED =		1<<4,
		MIS_UNDEFINED =		0xFFFFFFFF,
	};

	//MediaImage
	class CYMO_CORE_API MediaImage : public Job
	{
	public:
		virtual MediaFrame *get_frame() = 0;
		virtual QSize image_size() = 0;
		virtual void initialise(DataStream *stream) = 0;
		virtual void load() = 0;
		virtual bool process_load(MediaPool *pool) = 0;
		virtual void release_frame(MediaFrame *frame) = 0;
		virtual MediaImageStatus status() const { return (MediaImageStatus)_status;  }
		virtual void unload() = 0;				

	public:
		const QString &type_name() const { return _type_name; }

	public:
		static const int DEAD_STATUS = MIS_NONE | MIS_ERROR;
		static const int SCHEDULE_STATUS = MIS_LOADING;

	protected:
		MediaImage(const QString &image_type);
		virtual ~MediaImage();

	protected: //overriden from Job
		bool do_one_loop(JobThread *job_thread);
		virtual bool is_schedulable() const;

	protected:
		void set_status(MediaImageStatus new_status);

	private:
		MediaManager *_manager;
		QString _type_name;		

		friend class MediaManager;
	};

}

#endif //CYMO_MEDIA_IMAGE_H