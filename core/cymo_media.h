//Gilles Cadet (August 2009)

#ifndef CYMO_MEDIA_H
#define CYMO_MEDIA_H

#include "cymo_core.h"

#include <QByteArray>
#include <QSize>
#include <QVector>

class QImage;

namespace CYMO
{

	class MediaPool;

	//MediaSound
	template <typename SAMPLE_TYPE>
	class MediaSound
	{
	public:
		int channel_count() const { return _channel_count; }
		virtual float duration() const { return (_pcm.size() / _channel_count) / _rate; }
		const QVector<SAMPLE_TYPE> &pcm() const { return _pcm; }
		int byte_count() const  { return _pcm.size() * _sample_size; }
		size_t sample_count() const  { return (_pcm.size() / _channel_count); }
		size_t sample_pos() const  { return _sample_pos; }
		int sample_size() const  { return _sample_size; }		
		float rate() const { return _rate; }		
		float power() const { return _power; }
		float position() const { return _sample_pos / _rate; }
		int position_ms() const { return _sample_pos  * 1000 / (int)_rate; }

	public:
		void compute_power()
		{
			static const float inv_max = 1.0f / (2 << (sizeof(SAMPLE_TYPE) * 8 - 1));
			_power = 0.0f;	
			if (_pcm.isEmpty())
				return;
			for (int i = 0; i < _pcm.size(); i++) {
				const float amplitude = _pcm[i] * inv_max;
				_power += amplitude * amplitude;
			}
			_power /= _pcm.size();
		}
		void copy_data(const MediaSound<SAMPLE_TYPE> &other) 
		{
			from_data(other.to_data());
		}
		void from_data(const QByteArray &data) 
		{
			_pcm.resize(data.size() / _sample_size);
			memcpy(_pcm.data(), data.data(), data.size());
			_power = 0.0f;
		}
		QByteArray to_data() const
		{
			return QByteArray::fromRawData((const char *)_pcm.data(), _pcm.size() * _sample_size);
		}

	public:
		QVector<SAMPLE_TYPE> &pcm() { return _pcm; }

	private:
		void _init(int channel_count, float rate, size_t sample_pos) 
		{
			_channel_count = channel_count;
			_rate = rate;
			_sample_pos = sample_pos;
			_sample_size = sizeof(SAMPLE_TYPE);
			_power = 0.0f;
		}
		void _clear()
		{
			_pcm.clear();
			_power = 0.0f;
		}

	protected:
		MediaSound(MediaPool *media_pool, int channel_count, float rate, size_t sample_pos) : _media_pool(media_pool) 
		{ 
			_init(channel_count, rate, sample_pos); 
		}
		virtual ~MediaSound() 
		{ 
			_clear(); 
		}

	protected:
		MediaPool *_media_pool;
		int _channel_count;		
		QVector<SAMPLE_TYPE> _pcm;
		float _rate;
		size_t _sample_pos;
		int _sample_size;
		float _power;

		friend class MediaPool;
	};

	//MediaSound8
	class CYMO_CORE_API MediaSound8 : public MediaSound<char>
	{
	public:
		void _release();

	protected:
		MediaSound8(MediaPool *media_pool, int channel_count, float rate, size_t sample_pos);
		virtual ~MediaSound8();

		friend class MediaPool;
	};

	//MediaSound16
	class CYMO_CORE_API MediaSound16 : public MediaSound<short>
	{
	public:
		void _release();

	private:
		MediaSound16(MediaPool *media_pool, int channel_count, float rate, size_t sample_pos);
		virtual ~MediaSound16();

		friend class MediaPool;
	};

	//MediaCompressedSound
	class CYMO_CORE_API MediaCompressedSound : public MediaSound8
	{
	};

	//MediaFrame
	class CYMO_CORE_API MediaFrame
	{
	public:
		int byte_count() const { return _image_size.width() * _image_size.height() * 4; }
		size_t frame_pos() const  { return _frame_pos; }
		unsigned char *image() const { return _image; }
		const QSize &image_size() { return _image_size; }
		float rate() const { return _rate; }
		float position() const { return _frame_pos / _rate; }
		bool transparent() const { return _transparent; }

	public:
		unsigned char *image();

	public:
		void _release();

	private:
		MediaFrame(MediaPool *media_pool, const QSize &size, float rate, size_t frame_pos, bool transparent = false);
		virtual ~MediaFrame();

	private:
		void _init(const QSize &size, float rate, size_t frame_pos, bool transparent = false);
		void _clear();

	private:
		MediaPool *_media_pool;
		unsigned char *_image;
		QSize _image_size;
		size_t _frame_pos;
		float _rate;
		bool _transparent;

		friend class MediaPool;
	};

}

#endif //CYMO_MEDIA_H
