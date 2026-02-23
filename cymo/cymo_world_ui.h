//Gilles Cadet (August 2009)

#ifndef CYMO_WORLD_UI_H
#define CYMO_WORLD_UI_H

#include "cymo_precompiler.h" 

#include "cymo_game_ui.h" 
#include "cymo_singleton.h" 

#include <QHash>
#include <QObject>
#include <QString>

#include "OgreCommon.h"

namespace CYMO
{
	
	class KeyValueList;	
	class World;

	//WorldUI
	class WorldUI : public GameUI, public Singleton<WorldUI>
	{

		Q_OBJECT		

	public:
		void hide_widget(QObject *object);	

	protected: //overridden from GameInterface
		//called from main thread
		bool initialise();

	protected: //overridden from GameInterface
		//called from main thread
		void _on_active_widget(const QString &name, const QString &action, const KeyValueList &keys);
		void _on_attach_widgets();
		void _on_create_widget(const QString &name, const KeyValueList &keys);
		void _on_destroy_widget(const QString &name);	
		void _on_detach_widgets();
		void _on_post_event(const QString &name, QEvent *event);

	protected: //overriden from QObject
		void timerEvent(QTimerEvent *event);

	private slots: //connected to QDesktopWidget
		void _update_screens_size(int screen);

	private:
		QObject *_widget(const QString &widget_name);	

	private:
		WorldUI();
		virtual ~WorldUI();

	private:
		QHash<QString, QObject *> _widgets;
		bool _show_stats;

		friend class Singleton<WorldUI>;
		friend class WebPageController;
	};

}

#endif //CYMO_WORLD_INTERFACE_H