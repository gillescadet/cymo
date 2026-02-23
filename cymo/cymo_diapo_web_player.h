//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_WEB_PLAYER_H
#define CYMO_DIAPO_WEB_PLAYER_H

#include "cymo_precompiler.h"

#include "cymo_diapo_media_player.h"

#include <QString>

namespace CYMO
{

	class AsynchronousStreamLoader;
	class NetStreamPack;
	class WebPageDelegate;

	//DiapoWebPlayer
	class DiapoWebPlayer : public DiapoMediaPlayer
	{
	public:
		DiapoWebPlayer(Archive *archive, QSize web_page_size);
		virtual ~DiapoWebPlayer();

	public: //overriden from DiapoMediaPlayer
		MediaFrame *get_next_frame();
		MediaSound16 *get_next_sound();
		void initialise();
		void mute(bool muted);
		void play();
		float position();
		void set_duration(float duration) {}
		void set_position(float position);
		void stop();
		void update(float delta);

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface();
		AdaptativeSoundInterface *get_adaptative_sound_interface();
	
	private:
		void _check_web_page();
		void _initialise_load();
		void _terminate_load();

	private:
		WebPageDelegate *_web_page_delegate;
		QSize _web_page_size;
		QString _url;
		NetStreamPack *_pack;
		AsynchronousStreamLoader *_stream_loader;
		bool _playing;
	};

}

#endif //CYMO_DIAPO_WEB_PLAYER_H