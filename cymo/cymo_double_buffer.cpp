//Gilles Cadet (August 2009)

#include "cymo_double_buffer.h"

#include <QMutex>

namespace CYMO
{

	//DoubleBufferData
	class DoubleBufferData
	{
	public:
		DoubleBufferData(const QSize &size, QImage::Format format, bool copy_back_to_front)
		{
			images[0] = new QImage(size, format);
			images[1] = new QImage(size, format);
			lock_id = 0;
			locked = false;
			swapped = false;
			copy = copy_back_to_front;
		}
		~DoubleBufferData()
		{
			delete images[0];
			delete images[1];
		}
		const int back_id() { return ~lock_id & 1; }
		const int front_id() { return lock_id & 1; }

	public:
		QMutex mutex;
		QImage *images[2];
		int lock_id;
		bool locked;
		bool swapped;
		bool copy;
	};
}

using namespace CYMO;

//DoubleBuffer

DoubleBuffer::DoubleBuffer(const QSize &size, QImage::Format format, bool copy_back_to_front)
{
	_d = new DoubleBufferData(size, format, copy_back_to_front);
}

DoubleBuffer::~DoubleBuffer()
{
	delete _d;
}

int DoubleBuffer::lock() const
{
	_d->mutex.lock();
	if (_d->swapped) _d->locked = true;
	return _d->lock_id;
}

void DoubleBuffer::unlock(int lock_id) const
{
	if (_d->locked & (lock_id == _d->lock_id)) {
		_d->locked = false;
		_d->mutex.unlock();
	}
}

QImage *DoubleBuffer::back()
{
	return _d->images[_d->back_id()];
}

const QImage *DoubleBuffer::front(int lock_id) const
{
	return (_d->locked & (lock_id == _d->lock_id)) ? _d->images[_d->front_id()] : NULL;
}

void DoubleBuffer::swap()
{
	QMutexLocker locker(&_d->mutex);
	if (_d->copy) {
		QImage *bi = _d->images[_d->back_id()], *fi = _d->images[_d->front_id()];
		memcpy(fi->bits(), bi->bits(), bi->numBytes());
		_d->lock_id += 2; //no swapping to keep locality
	}
	else _d->lock_id++;
	_d->swapped = true;
}