//Gilles Cadet (January 2010)

#include "cymo_core.h"

#ifndef CYMO_ADAPTATIVE_CLIP_H
#define CYMO_ADAPTATIVE_CLIP_H

#include "cymo_adaptative_media_streams.h"

#include <QVector>

namespace CYMO
{

	class DataStream;
	class MediaClip;

	//AdaptativeClipLayer
	class CYMO_CORE_API AdaptativeClip : public AdaptativeMediaLayer, public AdaptativeSoundStreams, public AdaptativeImageStreams
	{
	public:
		AdaptativeClip(const QString &clip_type, float buffer_duration);
		virtual ~AdaptativeClip();

	public:
		void add_stream(DataStream *stream, bool audio, bool video, int level_weight, QSize level_size);
		bool is_initialised() const;
		MediaClip *main_clip();

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface();
		AdaptativeSoundInterface *get_adaptative_sound_interface();

	public: //overriden from AdaptativeSoundInterface
		int get_sound_level() const;
		void select_sound_level(int level);
	
	public: //overriden from AdaptativeImageInterface
		int get_image_level() const;
		void select_image_level(int level);

	private:
		void _init_stream(MediaClip *media_clip, DataStream *stream);

	private:
		const float _buffer_duration;
		int _current_audio_index;
		int _current_video_index;
		MediaClip *_main_clip;
		QVector<MediaClip *> _audio_clips;
		QVector<MediaClip *> _video_clips;
		
	};

}

#endif //CYMO_ADAPTATIVE_CLIP_H