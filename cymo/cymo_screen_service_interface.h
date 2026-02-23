//Gilles Cadet (March 2010)

#ifndef CYMO_SCREEN_SERVICE_INTERFACE_H
#define CYMO_SCREEN_SERVICE_INTERFACE_H

#include "cymo_precompiler.h"

#include "cymo_service.h"

#include <QSize>

namespace CYMO
{

	class Screen;
	class TitleScreen;
	class WidgetScreen;

	//ScreenServiceInterface
	class ScreenServiceInterface : public ServiceInterface
	{
	public:		
		virtual Screen *create_media_screen(QString name, QString entity_name, QString ressource, bool manual) = 0;
		virtual TitleScreen *create_title_screen(QString name, QString entity_name, QSize size, bool billboard = true, QString custom_material = "title_screen") = 0;
		virtual WidgetScreen *create_widget_screen(QString name, QString entity_name, QSize size, bool focusable) = 0;
		virtual void destroy_screen(QString name) = 0;
		virtual int get_new_image_level(QString name) = 0;
		virtual int get_new_sound_level(QString name) = 0;
		virtual Screen *get_screen_by_name(QString name) = 0;
		virtual Screen *get_screen_by_index(int index) = 0;		
		virtual int get_screen_count() = 0;
		virtual bool load_from_file(QString file_name) = 0;
		virtual int get_max_weight() = 0;
		virtual void set_max_weight(int max_weight) = 0;
		virtual bool get_show_grid() = 0;
		virtual void set_show_grid(bool show_grid) = 0;

	};

}

#endif //CYMO_ROBOT_SERVICE_INTERFACE_H
