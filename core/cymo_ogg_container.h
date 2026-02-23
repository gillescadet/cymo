//Gilles Cadet (September 2009)

#ifndef CYMO_OGG_CONTAINER_H
#define CYMO_OGG_CONTAINER_H

#include "cymo_core.h"
#include "cymo_media_container.h"

namespace CYMO
{

	//OggContainer
	class OggContainer : public MediaContainer
	{
	public:
		OggContainer();
		virtual ~OggContainer();

	public:	
		int duration();
		bool initialise(DataStream *data_stream);
		void *get_packet(int stream_id, int rank);
		int get_packet_rank(int stream_id, float t);

	protected:
		bool _initialized;
		DataStream *_data_stream;
		int _duration;
	};

}

#endif //CYMO_OGG_CONTAINER_H
