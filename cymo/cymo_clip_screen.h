//Gilles Cadet (October 2009)

#ifndef CYMO_CLIP_SCREEN_H
#define CYMO_CLIP_SCREEN_H

#include "cymo_precompiler.h"

#include "cymo_adaptative_media_layer.h"
#include "cymo_archive.h"
#include "cymo_screen.h"

namespace CYMO
{

	class AdaptativeClip;
	class NetStreamPack;
	class SoundPlayer;

	//ClipScreen
	class ClipScreen : public Screen, public AdaptativeMediaLayer
	{
		Q_OBJECT	

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface();
		AdaptativeSoundInterface *get_adaptative_sound_interface();

	public:		
		void play();
		void pause();
		void stop();
		void volume(float volume);
		float volume();

	public:
		QPointF get_box_min() const { return _v_min; }
		QPointF get_box_max() const { return _v_max; }
		float get_importance() const { return _importance; }
		void set_importance(float importance) { _importance = importance; }
		void set_importance(QPointF v_min,  QPointF v_max, float importance) { 
			_v_min = v_min;
			_v_max = v_max;
			_importance = importance;
		}
		int get_visibility() const { return _visibility; }
		void set_visibility(int visibility) { _visibility = __max(0, visibility); }

	public: //overriden from Screen
		void update(float delta_time);

	protected:
		ClipScreen(const QString &name, Ogre::Entity *entity, float buffer_duration, Archive *archive);
		virtual ~ClipScreen();

	protected:	//overriden from QObject
		bool event(QEvent* event);	

	private:
		AdaptativeClip *_adaptative_clip;
		Archive *_archive;
		SoundPlayer *_sp;
		OgreDynamicTexture *_last_texture;
		QString _key_mode;
		float _importance;
		QPointF _v_min;
		QPointF _v_max;
		int _visibility;
		float _volume;
		NetStreamPack *_pack;

		friend class ScreenService;

	};

}

#endif //CYMO_CLIP_SCREEN_H