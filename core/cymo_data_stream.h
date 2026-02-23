//Gilles Cadet (August 2009)

#ifndef CYMO_DATA_STREAM_H
#define CYMO_DATA_STREAM_H

#include "cymo_core.h"

#include "stdio.h"

#include <QString>

namespace CYMO
{

	//DataStream
	class CYMO_CORE_API DataStream
	{
	public:
		DataStream(const QString &name) : _name(name) {}
	
	public:
		const QString &stream_name() const { return _name; }
	
	public:
		virtual void close() {}
		virtual bool eos() { return false; }
		virtual bool open() { return false; }
		virtual size_t read(char *buffer, size_t len)
		{
			(void)buffer;
			(void)len;
			return 0;
		}
		virtual bool remote() = 0;
		virtual void reset() { seek(0, SEEK_SET); }
		virtual bool seek(size_t offset, int seek_op = SEEK_SET)
		{
			(void)offset;
			(void)seek_op;
			return false;
		}
		virtual size_t size() { return 0; }
		virtual size_t tell() { return 0; }

	private:
		const QString _name;

	};

}

#endif //CYMO_DATA_STREAM_H
