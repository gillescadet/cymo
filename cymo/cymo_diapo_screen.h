//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_SCREEN_H
#define CYMO_DIAPO_SCREEN_H

#include "cymo_precompiler.h"

#include "cymo_adaptative_media_layer.h"
#include "cymo_archive.h"
#include "cymo_diapo_player_listener.h"
#include "cymo_screen.h"

#include <QTime>

namespace CYMO
{

	class AsynchronousStreamLoader;
	class Diapo;
	class DiapoPlayer;
	class DiapoPlayerRessource;
	class DiapoSlide;
	class NetStreamPack;
	class SoundPlayer;

	//DiapoScreen
	class DiapoScreen : public Screen, public AdaptativeMediaLayer, public DiapoPlayerListener
	{
		Q_OBJECT	

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface();
		AdaptativeSoundInterface *get_adaptative_sound_interface();

	public: //overriden from DiapoPlayerListener
		int get_new_image_level();
		int get_new_sound_level();

	public:		
		float get_position() const;
		QString get_title() const;
		bool has_audio();
		bool is_ready() const;
		void play();
		void set_position(float position);
		void stop();		
		void volume(float volume);
		float volume();
	
	public: //overriden from Screen
		void update(float delta_time);

	protected:		
		DiapoScreen(const QString &name, Ogre::Entity *entity, const Archive *archive);
		virtual ~DiapoScreen();

	protected:	//overriden from QObject
		bool event(QEvent* event);	

	private:
		void _create_player(const QByteArray &diapo_content);
		QTime _ms_to_time(int position_ms);
		QString _slide_title(DiapoSlide *slide);
		QString _slide_to_text(DiapoSlide *slide);
		void _show_information_state();

	private:
		Diapo *_diapo;
		DiapoPlayer *_diapo_player;
		DiapoPlayerRessource *_player_ressource;
		SoundPlayer *_sp;
		OgreDynamicTexture *_last_texture;
		QString _key_mode;
		float _volume;
		AsynchronousStreamLoader *_stream_loader;
		NetStreamPack *_pack;
		int _information_state;
		float _information_time;
		
		friend class ScreenService;
	};

}

#endif //CYMO_DIAPO_SCREEN_H