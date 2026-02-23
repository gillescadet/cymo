//Gilles Cadet (September 2009)

#ifndef CYMO_FILE_STREAM_H
#define CYMO_FILE_STREAM_H

#include "cymo_core.h"
#include "cymo_data_stream.h"

namespace CYMO
{

	//FileStream
	class CYMO_CORE_API FileStream : public DataStream
	{
	public:
		FileStream(const QString &file_name);
		virtual ~FileStream();

	public: //overriden from DataStream
		void close();
		bool eos();
		bool open();
		size_t read(char *buffer, size_t len);
		bool remote() { return false; }
		bool seek(size_t offset, int seek_op = SEEK_SET);
		size_t size();
		size_t tell();

	private:
		FILE *_f;
		QString _file_name;
		size_t _size;
	};

}

#endif //CYMO_FILE_STREAM_H