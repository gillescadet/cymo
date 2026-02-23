//Gilles Cadet (August 2009)

#ifndef CYMO_DOUBLE_BUFFER_H
#define CYMO_DOUBLE_BUFFER_H

#include "cymo_precompiler.h"

#include <QSize>
#include <QImage>

namespace CYMO
{
	//DoubleBuffer
	class DoubleBuffer
	{
	public:
		DoubleBuffer(const QSize &size, QImage::Format format, bool copy_back_to_front);
		virtual ~DoubleBuffer();

	public:
		//front access
		int lock() const; //Get a lock ID to access front image
		void unlock(int lock_id) const; //Release the front image
		const QImage *front(int lock_id) const; //Get the front image

		//back access
		QImage *back(); //Get the back image
		void swap(); //Swap back and front images

	private:
		class DoubleBufferData *_d;
	};
}

#endif //CYMO_DOUBLE_BUFFER_H