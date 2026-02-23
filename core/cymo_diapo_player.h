//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_PLAYER_H
#define CYMO_DIAPO_PLAYER_H

#include "cymo_core.h"

#include "cymo_adaptative_media_layer.h"

#include <QHash>
#include <QObject>
#include <QSet>

namespace CYMO
{

	class Diapo;
	class DiapoMediaPlayer;
	class DiapoPlayerListener;
	class DiapoPlayerRessource;
	class DiapoSlide;
	class MediaFrame;
	class MediaSound16;

	enum CYMO_CORE_API DiapoPlayerStatus
	{
		DPS_NONE,
		DPS_ERROR,
		DPS_INITIALISING,
		DPS_STOPPED,
		DPS_PLAYING
	};

	//DiapoPlayer
	class CYMO_CORE_API DiapoPlayer : public QObject, public AdaptativeMediaLayer, public AdaptativeImageInterface, public AdaptativeSoundInterface
	{

		Q_OBJECT

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface();
		AdaptativeSoundInterface *get_adaptative_sound_interface();

	public: //overriden from AdaptativeImageInterface
		int get_image_level_count() const;
		int get_image_level() const;
		QSize get_image_level_size(int level) const;
		int get_image_level_weight(int level) const;
		void select_image_level(int level);

	public: //overriden from AdaptativeSoundInterface
		int get_sound_level_count() const;
		int get_sound_level() const;
		int get_sound_level_weight(int level) const;
		void select_sound_level(int level);

	public:
		void add_listener(DiapoPlayerListener *listener);
		void remove_listener(DiapoPlayerListener *listener);
		void initialise(Diapo *diapo, DiapoPlayerRessource *player_ressource);

	public:
		Diapo *diapo() { return _diapo; }
		DiapoSlide *get_current_slide();
		MediaFrame *get_next_frame();
		MediaSound16 *get_next_sound();				
		void mute(bool muted);
		bool muted() const { return _muted; }
		void play();	
		float position();
		void release_frame(MediaFrame *frame);
		void release_sound(MediaSound16 *sound);
		void set_position(float position);
		DiapoPlayerStatus status() const { return _status; }
		void stop();
		void update(float delta_time);		

	signals:
		void playing(DiapoSlide *diapo_slide);
		void preparing(DiapoSlide *diapo_slide);
		void stopped(DiapoSlide *diapo_slide);	

	private:
		DiapoPlayer();
		virtual ~DiapoPlayer();

	private:
		AdaptativeImageInterface *_get_image_interface();
		AdaptativeSoundInterface *_get_sound_interface();
		const AdaptativeImageInterface *_get_image_interface() const;
		const AdaptativeSoundInterface *_get_sound_interface() const;
		DiapoMediaPlayer *_get_media_player(DiapoSlide *slide);
		const DiapoMediaPlayer *_get_media_player(DiapoSlide *slide) const;
		DiapoSlide *_get_slide(int position);
		void _select_adaptative_level(DiapoMediaPlayer *media_player);
		void _stop_cur_slide();

	private:
		Diapo *_diapo;
		DiapoPlayerRessource *_player_ressource;
		int _position_ms;
		DiapoSlide *_cur_slide;
		DiapoPlayerStatus _status;		
		DiapoMediaPlayer *_next_media_player;
		int _last_sound_weight;
		int _last_image_weight;
		QSize _last_image_size;
		bool _muted;
		QSet<DiapoPlayerListener *> _listeners;

		friend class DiapoPlayerManager;
	};

}

#endif //CYMO_DIAPO_PLAYER_H