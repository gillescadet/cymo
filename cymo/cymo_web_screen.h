//Gilles Cadet (August 2009)

#ifndef CYMO_WEB_SCREEN_H
#define CYMO_WEB_SCREEN_H

#include "cymo_precompiler.h"

#include "cymo_adaptative_media_layer.h"
#include "cymo_screen.h"

#include <QPoint>

namespace CYMO
{

	class Canvas;

	//WebScreen
	class WebScreen : public Screen, public AdaptativeMediaLayer
	{

		Q_OBJECT	

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface() { return NULL; }
		AdaptativeSoundInterface *get_adaptative_sound_interface() { return NULL; }

	public:		
		void set_url(const QString &url);

	public: //overriden from Screen
		void update(float delta_time);
		
	protected:
		WebScreen(const QString &name, Ogre::Entity *entity, QSize web_size);
		virtual ~WebScreen();
	
	protected: //overriden from QObject
		bool event(QEvent* event);	

	private:
		static int _web_screen_id;

	private:
		QSize _size;
		int _canvas_id;
		QString _web_page;
		const float _repaint_delay;
		float _repaint_time;
		float _zoom_fator;
		QPoint _last_point;

		friend class ScreenService;

	};

}

#endif //CYMO_SCREEN_WEB_H