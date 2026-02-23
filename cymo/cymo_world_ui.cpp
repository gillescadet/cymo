//Gilles Cadet (August 2009)

#include "cymo_world_ui.h"

#include "cymo_connector.h"
#include "cymo_game_ui_event.h"
#include "cymo_message.h"
#include "cymo_messenger.h"
#include "cymo_messenger3d.h"
#include "cymo_archive_selector.h"
#include "cymo_render_stats.h"
#include "cymo_stats.h"
#include "cymo_web_page.h"
#include "cymo_web_page_controller.h"
#include "cymo_world.h"

#include <QApplication>
#include <QDesktopWidget>
#include <QtDebug>

using namespace CYMO;

//WorldInterface

template<>
WorldUI *Singleton<WorldUI>::_instance = NULL;

WorldUI::WorldUI() 
{	
}

WorldUI::~WorldUI()
{
	QList<QObject *> all_objects = _widgets.values();
	for (int i = 0; i < all_objects.size(); i++)
		delete all_objects[i];
}	

void WorldUI::_update_screens_size(int screen)
{
	KeyValueList params;
	QDesktopWidget *dw = QApplication::desktop();
	for (int i = 0; i < dw->screenCount(); i++) {
		QRect rect = dw->availableGeometry(i);
		params.insert("screen" + qNum(i), qNum(rect.x()) + ' ' + qNum(rect.y()) + ' ' + qNum(rect.width()) + ' ' + qNum(rect.height()));
	}
	EventType update_screens_size = EventManager::instance()->get_type("update_screens_size");
	EventManager::instance()->enqueue_event(EventManager::instance()->create_event(update_screens_size, params));
}

bool WorldUI::initialise()
{	
	QDesktopWidget *dw = QApplication::desktop();
	connect(dw, SIGNAL(resized(int)), this, SLOT(_update_screens_size(int)));
	connect(dw, SIGNAL(screenCountChanged(int)), this, SLOT(_update_screens_size(int)));
	connect(dw, SIGNAL(workAreaResized(int)), this, SLOT(_update_screens_size(int)));
	_update_screens_size(-1);
	if (World::instance()->get_mode() == "release")
		_show_stats = false;
	else {
		//Archive selector
		ArchiveSelector *archive_selector = new ArchiveSelector("./media/archives");	
		_widgets.insert("archive_selector", archive_selector);
		archive_selector->show();
		//Connector
		Connector *connector = new Connector();		
		connect(this, SIGNAL(attach()), connector, SLOT(attach()));
		connect(this, SIGNAL(detach()), connector, SLOT(detach()));	
		_widgets.insert("connector", connector);
		connector->show();
		//Messenger
		Messenger *messenger = new Messenger();
		connect(this, SIGNAL(attach()), messenger, SLOT(attach()));
		connect(this, SIGNAL(detach()), messenger, SLOT(detach()));	
		_widgets.insert("messenger", messenger);
		//Stats
		RenderStats *stats = new RenderStats();	
		_widgets.insert("stats", stats);
		stats->show();
		//WebPageController
		WebPageController *web_page_controller = new WebPageController();	
		_widgets.insert("web_page_controller", web_page_controller);	
		//Stats
		Stats *ui_stats = new Stats();	
		_widgets.insert("ui_stats", ui_stats);	
		ui_stats->show();
		_show_stats = true;
		//timer
		startTimer(500);
	}	
	//Messenger3d
	Messenger3d *messenger3d = new Messenger3d();
	connect(this, SIGNAL(attach()), messenger3d, SLOT(attach()));
	connect(this, SIGNAL(detach()), messenger3d, SLOT(detach()));	
	messenger3d->setObjectName("messenger3d");
	_widgets.insert(messenger3d->objectName(), messenger3d->controller());
	return true;
}

void WorldUI::_on_active_widget(const QString &name, const QString &action, const KeyValueList &keys)
{
	QObject *widget = _widgets.value(name, NULL);
	if (widget)
		QApplication::postEvent(widget, new ActiveWidgetEvent(this, name, action, keys));
}

void WorldUI::_on_create_widget(const QString &name, const KeyValueList &keys)
{
	if (_widgets.value("name", NULL)) {
		qWarning() << "[WorldUI::_on_active_widget] widget already created";
		return;
	}
	const QString class_name = keys.value("class", "");
	if (class_name.isEmpty()) {
		qWarning() << "[WorldUI::_on_active_widget] class not specified";
		return;
	}
	if (class_name == "Message") {
		Message *message = new Message();
		_widgets.insert(name, message->controller());
	}
	else if (class_name == "WebPage") {
		const int width = keys.value("width", "800").toInt();
		const int height = keys.value("height", "600").toInt();
		WebPage *web_page = new WebPage(QSize(width, height));
		_widgets.insert(name, web_page);
	}
	else if (class_name == "Stats") {
		if (_show_stats) {
			//Sheduler stats
			Stats *stats = new Stats();
			_widgets.insert(name, stats);
			stats->show();
		}
	}
}

void WorldUI::_on_destroy_widget(const QString &name)
{
	QObject *widget = _widgets.take("name");
	if (!widget) {
		qWarning() << "[WorldUI::_on_active_widget] widget not defined";
		return;
	}
	delete widget;
}

void WorldUI::_on_post_event(const QString &name, QEvent *event)
{
	QObject *widget = _widgets.value(name, NULL);
	if (widget)
		QApplication::sendEvent(widget, event);
	delete event;
}

QObject *WorldUI::_widget(const QString &widget_name)
{
	return _widgets.value(widget_name, NULL);
}

void WorldUI::timerEvent(QTimerEvent *event)
{
	if (!_show_stats)
		return;
	KeyValueList stat_list;
	get_stats(stat_list);
	active_widget("ui_stats", "set", stat_list);
}

void WorldUI::hide_widget(QObject *object)
{
	QString object_name = object->objectName();
	EventType hide_widget = EventManager::instance()->get_type("hide_widget");
	EventManager::instance()->enqueue_event(EventManager::instance()->create_event(hide_widget, KeyValueList("widget", object_name)));
}