//Gilles Cadet (November 2009)

#ifndef CYMO_MEDIA_CODER_H
#define CYMO_MEDIA_CODER_H

#include "cymo_core.h"

#include <QThread>

namespace CYMO
{

	//VoiceCoder
	class VoiceCoder : public QThread
	{
	public:
		VoiceCoder();
		virtual ~VoiceCoder();

	public:
		MediaSound16 *get_empty_sound();
		void add_sound(MediaSound16 *sound);
		void release_sound(MediaSound16 *sound);
		MediaCompressedSound *get_compressed_sound();
		void release_compressed_sound(MediaCompressedSound *);

	private:
		MediaPool *_pool;
	};

}

#endif //CYMO_MEDIA_CODER_H