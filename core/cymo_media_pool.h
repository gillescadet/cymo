//Gilles Cadet (October 2009)

#ifndef CYMO_MEDIA_POOL
#define CYMO_MEDIA_POOL

#include "cymo_core.h"

#include <QHash>
#include <QMutex>
#include <QSize>
#include <QStack>
#include <QVector>

namespace CYMO
{

	class MediaFrame;
	class MediaSound8;
	class MediaSound16;
	class MemoryAllocator;

	//MediaPool
	class CYMO_CORE_API MediaPool
	{
	
	public:
		MediaPool();
		virtual ~MediaPool();

	public:
		MediaFrame *get_frame(const QSize &size, float rate = 1.0f, size_t frame_pos = 0, bool transparent = false);
		MediaFrame *get_transparent_frame(const QSize &size);
		MediaSound8 *get_sound8(int channel_count, float rate, size_t sample_pos);
		MediaSound16 *get_sound16(int channel_count, float rate, size_t sample_pos);

	public:
		void _release_frame(MediaFrame *frame);
		void _release_sound8(MediaSound8 *sound);
		void _release_sound16(MediaSound16 *sound);

	private:
		QMutex _mutex;
		QVector<MediaFrame *> _created_frames;
		QVector<MediaSound8 *> _created_sounds8;
		QVector<MediaSound16 *> _created_sounds16;
		QStack<MediaFrame *> _free_frames;
		QStack<MediaSound8 *> _free_sounds8;
		QStack<MediaSound16 *> _free_sounds16;
		MemoryAllocator *_ma;
	
	};
}

#endif //CYMO_MEDIA_POOL