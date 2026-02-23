//Gilles Cadet (August 2009)

#ifndef CYMO_NET_STREAM_H
#define CYMO_NET_STREAM_H

#include "cymo_core.h"
#include "cymo_net_object.h"

namespace CYMO
{

	class MediaStream;

	//NetStream
	class CYMO_CORE_API NetStream : public NetObject
	{
	public:
		NetStream(const QString &name);
		virtual ~NetStream();

	public:
		int read(int len);

	private:
		MediaStream *_stream;
	};

}

#endif //CYMO_NET_STREAM_H