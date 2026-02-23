//Gilles Cadet (November 2009)

#ifndef CYMO_TITLE_SCREEN_H
#define CYMO_TITLE_SCREEN_H

#include "cymo_precompiler.h"

#include "cymo_screen.h"

namespace CYMO
{

	class Canvas;

	//TitleScreen
	class TitleScreen : public Screen
	{

		Q_OBJECT	

	public:
		TitleScreen(const QString &name, Ogre::Entity *entity, QSize title_size, const QString &custom_material = "title_screen");
		virtual ~TitleScreen();

	public:		
		void set_title(const QString &title, bool adjust = true);

	public: //overriden from Screen
		void update(float delta_time);
		
	protected: //overriden from QObject
		bool event(QEvent* event);	

	private:
		void _clean_paint();
		void _paint();

	private:
		const float _repaint_delay;
		float _repaint_time;
		QSize _size;
		Canvas *_canvas;
		QString _title;	
		bool _adjust;
		bool _dirty;
		bool _focus;
		QString _player_name;
		int _canvas_id;
	};

}

#endif //CYMO_TITLE_SCREEN_H