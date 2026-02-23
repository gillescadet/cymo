//Gilles Cadet (December 2009)

#ifndef CYMO_DEBUG_H
#define CYMO_DEBUG_H

//#define CYMO_DEBUG

#ifdef CYMO_DEBUG

#include "cymo_graphics.h"
#include "cymo_singleton.h"

#include <QWidget>

class Ui_Debug;

namespace CYMO
{

	//Debug
	class CYMO_GRAPHICS_API Debug : public QWidget, public Singleton<Debug>
	{

		Q_OBJECT

	public:
		Debug();
		virtual ~Debug();

	public:
		void clear();
		void trace(const QString &text);
		QObject *observer() { return _observer; }
		void set_observer(QObject *observer) { _observer = observer; }

	signals:
		void _add_trace(const QString &text);

	private slots:
		void _on_add_trace(const QString &text);

	private:
		Ui_Debug *_ui;
		QObject *_observer;
	};

}

#endif

#endif //CYMO_DEBUG_H