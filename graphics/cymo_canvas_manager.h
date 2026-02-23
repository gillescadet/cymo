//Gilles Cadet (December 2009)

#ifndef CYMO_CANVAS_MANAGER_H
#define CYMO_CANVAS_MANAGER_H

#include "cymo_graphics.h"

#include "cymo_singleton.h"

#include <QMutex>
#include <QSize>
#include <QVector>

namespace CYMO
{

	class Canvas;

	//CanvasManager
	class CYMO_GRAPHICS_API CanvasManager : public Singleton<CanvasManager>
	{
	public:
		Canvas *canvas(int canvas_id);
		int create_canvas(QSize size);
		void destroy_canvas(int canvas_id);

	public:
		Canvas *get_most_recently_used(QVector<int> canvas_ids);

	private:
		CanvasManager();
		virtual ~CanvasManager();

	private:
		QVector<Canvas *> _canvas_vector;
		int _free_canvas_id;
		QMutex _mutex;

		friend class Singleton<CanvasManager>;
	};

}

#endif //CYMO_CANVAS_MANAGER_H