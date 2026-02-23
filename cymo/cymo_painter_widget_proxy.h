//Gilles Cadet (August 2009)

#ifndef CYMO_PAINTER_WIDGET_PROXY_H
#define CYMO_PAINTER_WIDGET_PROXY_H

#include "cymo_precompiler.h"

#include <QObject>
#include <QPointer>

class QPainter;
class QRegion;
class QWidget;

namespace CYMO
{

	//PainterWidgetProxy
	class PainterWidgetProxy : public QObject
	{
	
		Q_OBJECT

	public:
		PainterWidgetProxy(QWidget *widget, QObject *parent);
		virtual ~PainterWidgetProxy();

	public:	
		void render(QPainter *painter, const QRegion &region);

	private:
		QPointer<QWidget> _widget;

	};

}

#endif //CYMO_PAINTER_WIDGET_PROXY_H