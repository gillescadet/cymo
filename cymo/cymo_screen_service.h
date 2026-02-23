//Gilles Cadet (March 2010)

#ifndef CYMO_SCREEN_SERVICE_H
#define CYMO_SCREEN_SERVICE_H

#include "cymo_precompiler.h"

#include "cymo_screen_service_interface.h"
#include "cymo_service.h"

#include <QHash>
#include <QSize>
#include <QVector>

//#define DEBUG_CYMO_SCREEN_SERVICE_STATS

namespace CYMO
{

	class DiapoScreen;
	class ScreenItem;
	class ScreenServiceWrapper;
	class WidgetScreen;

	//ScreenService
	class ScreenService : public Service, public ScreenServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		ScreenServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:
		ScreenService(const QString &name);
		virtual ~ScreenService();

	private: //overriden from ScreenServiceInterface	
		TitleScreen *create_title_screen(QString name, QString entity_name, QSize size, bool billboard = true, QString custom_material = "title_screen");
		Screen *create_media_screen(QString name, QString entity_name, QString ressource, bool manual);
		WidgetScreen *create_widget_screen(QString name, QString entity_name, QSize size, bool focusable);
		void destroy_screen(QString name);
		int get_new_image_level(QString name);	
		int get_new_sound_level(QString name);
		Screen *get_screen_by_name(QString name);
		Screen *get_screen_by_index(int index);
		int get_screen_count();		
		bool load_from_file(QString file_name);
		int get_max_weight();
		void set_max_weight(int max_weight);
		bool get_show_grid();
		void set_show_grid(bool show_grid);

	private:
		void _adapt_resolution();
		void _clear();
		int _cascaded_adaptation(int remaining_weight, QList<ScreenItem *>::iterator it, QList<ScreenItem *>::iterator end, bool last_try, float previous_quality = 0.0f, bool just_check = false);
		void _do_fade(ScreenItem *item, bool in);
		bool _is_there_one_audio_manual_playing();
		int _global_time();
		void _update_diapo(ScreenItem *screen_item, float elapsed_time);

	private:		
		ScreenServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		QHash<QString, ScreenItem *> _screens;	
		QVector<ScreenItem *> _items;
		QList<ScreenItem *> _sorted_list;
		int _last_visibility_update_count;
		float _last_update;
		int _max_weight;
		int _remaining_weight;
		float _relative_tolerance;
#ifdef DEBUG_CYMO_SCREEN_SERVICE_STATS
		bool _stat_widget_created;
		int _update_count;
#endif
		bool _show_grid;
		bool _streamer_is_connected;

		friend class ScreenItem;
		friend class ServiceManagerWorldPlugin;
	};

}

#endif //CYMO_SCREEN_SERVICE_H