//Gilles Cadet (August 2009)

#include "cymo_painter_widget_proxy.h"

#include <QWidget>

using namespace CYMO;

PainterWidgetProxy::PainterWidgetProxy(QWidget *widget, QObject *object) : QObject(object),
_widget(widget)
{
	_widget->setAttribute(Qt::WA_DontShowOnScreen);
    _widget->ensurePolished();
    _widget->setAttribute(Qt::WA_QuitOnClose, false);
}

PainterWidgetProxy::~PainterWidgetProxy()
{
}

void PainterWidgetProxy::render(QPainter *painter, const QRegion &region)
{
	if (!_widget || !_widget->isVisible()) 
		return;
	_widget->render(painter, _widget->pos(), region);
}