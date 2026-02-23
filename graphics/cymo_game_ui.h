//Gilles Cadet (December 2009)

#ifndef CYMO_GAME_UI_H
#define CYMO_GAME_UI_H

#include "cymo_graphics.h" 

#include "cymo_key_value_list.h" 

#include <QHash>
#include <QObject>

class QString;

namespace CYMO
{

	//GameUI
	class CYMO_GRAPHICS_API GameUI : public QObject
	{

		Q_OBJECT

	public:
		GameUI(); //created in main thread
		virtual ~GameUI();

	protected: //called from main thread
		virtual bool initialise() = 0;

	public: //could be called from other threads
		void active_widget(const QString &name, const QString &action, const KeyValueList &keys = KeyValueList());
		void attach_widgets();
		void create_widget(const QString &name, const KeyValueList &keys = KeyValueList());
		void detach_widgets();
		void destroy_widget(const QString &name);				
		void post_event(const QString &name, QEvent *event);	

	protected slots: //called from main thread
		virtual void _on_active_widget(const QString &name, const QString &action, const KeyValueList &keys) = 0;
		virtual void _on_create_widget(const QString &name, const KeyValueList &keys) = 0;
		virtual void _on_destroy_widget(const QString &name) = 0;
		virtual void _on_post_event(const QString &name, QEvent *event) = 0;	

	signals:		
		void attach();
		void detach();
		void external_active_widget(const QString &name, const QString &action, const KeyValueList &keys);
		void external_create_widget(const QString &name, const KeyValueList &keys);
		void external_destroy_widget(const QString &name);
		void external_post_event(const QString &name, QEvent *event);

	protected:
		void get_stats(KeyValueList &stats);

	private:
		void _end_bench();
		void _start_bench(const QString &widget, const QString &action);

	private:
		QHash<QString, int> _benches;
		QHash<QString, int>::iterator _current_bench_timing;
		int _current_bench_start_time;
		int _all_count;
		int _all_timing;

		friend class ActiveWidgetEvent;
		friend class GameEngine;		
	};

}

#endif CYMO_GAME_UI_H