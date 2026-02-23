//Gilles Cadet (August 2009)

#include "cymo_file_stream.h"

using namespace CYMO;

//FileStream

FileStream::FileStream(const QString &file_name) : DataStream(file_name),
_f(NULL),
_file_name(file_name),
_size(0)
{
}

FileStream::~FileStream()
{
	close();
}

bool FileStream::open()
{
	if (!_f) 
		_f = fopen(_file_name.toAscii(), "rb");		
	return _f;	
}

void FileStream::close()
{
	if (_f) {
		fclose(_f);
		_f = NULL;
	}
}

bool FileStream::eos()
{
	if (!_f) 
		return false;
	return feof(_f);
}

size_t FileStream::read(char *buffer, size_t len)
{
	if (!_f) 
		return 0;
#if 0
	if ((rand() % 10) == 0) {
		memset(buffer, 0, len);
		return len;
	}
#endif 
	return fread(buffer, 1, len, _f);
}

bool FileStream::seek(size_t offset, int seek_op)
{
	if (!_f) return 0;
	return fseek(_f, offset, seek_op) == 0;
}

size_t FileStream::size()
{
	if (!_f) return 0;
	if (!_size) {
		size_t cur_pos = ftell(_f);
		fseek(_f, 0, SEEK_END);
		_size = ftell(_f);
		fseek(_f, cur_pos, SEEK_SET);
	}
	return _size;
}

size_t FileStream::tell()
{
	if (!_f) return 0;
	return ftell(_f);
}
