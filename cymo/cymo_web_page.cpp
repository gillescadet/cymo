//!Gilles Cadet (August 2009)

#include "cymo_web_page.h"

#include "cymo_canvas.h"
#include "cymo_canvas_manager.h"
#include "cymo_game_ui_event.h"

//#define CYMO_WEB_PAGE_USE_VIEW
//#define CYMO_WEB_PAGE_USE_GRAPHICS

//#define CYMO_WEB_PAGE_USE_TRANSPARENT_PALETTE

#include <QApplication>
#include <QEvent>
#include <QPainter>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsWebView>
#include <QUrl>
#include <QWebFrame>
#include <QWebPage>
#include <QWebView>
#if defined(CYMO_WEB_PAGE_USE_VIEW)
#include <QWidget>
#endif

namespace CYMO
{

	//WebPageGraphicsView
	class WebPageGraphicsView : public QGraphicsView
	{
	public:
		WebPageGraphicsView(QGraphicsScene *scene) : QGraphicsView(scene)
		{
		}
	public:
		bool event(QEvent *event)
		{
			//return QWidget::event(event);
			return QGraphicsView::event(event);
		}
	};

}

using namespace CYMO;

//WebPage

WebPage::WebPage(QSize size) : 
_is_back(true),
_use_transparent_color(true),
_has_focus(false)
{	
#if defined(CYMO_WEB_PAGE_USE_VIEW)	
	_web_page = new QWebPage;
	_web_view = new QWebView;
	_web_view->setPage(_web_page);
#ifdef CYMO_WEB_PAGE_USE_GRAPHICS	
	_web_view->resize(size);
	_scene = new QGraphicsScene;
	//_scene->addItem(_web_view);
	_scene->addWidget(_web_view);
	_view = new WebPageGraphicsView(_scene);
	_view->setAttribute(Qt::WA_DontShowOnScreen);
	_view->move(0, 0);
	_view->resize(size);
	//_view->show();
#else	
	_web_view->move(0, 0);
	_web_view->resize(size);
	_web_view->setAttribute(Qt::WA_DontShowOnScreen);
	_web_view->ensurePolished();
#ifdef CYMO_WEB_PAGE_USE_TRANSPARENT_PALETTE
	QPalette palette = _web_view->palette();
	palette.setBrush(QPalette::Base, Qt::transparent);
	_web_page->setPalette(palette);
	//_web_view->setAttribute(Qt::WA_OpaquePaintEvent, false);
#endif
#endif
#else
	_web_page = new QWebPage;
#ifdef CYMO_WEB_PAGE_USE_TRANSPARENT_PALETTE
	QPalette palette = _web_page->palette();
	palette.setBrush(QPalette::Base, Qt::transparent);
	_web_page->setPalette(palette);
#endif
#endif	
	//use these settings for all pages	
#if defined(CYMO_WEB_PAGE_USE_VIEW)	
	QWebSettings *web_settings = _web_view->settings();
#else
	QWebSettings *web_settings = _web_page->settings();
#endif
	web_settings->setAttribute(QWebSettings::AutoLoadImages, true);
	web_settings->setAttribute(QWebSettings::JavascriptEnabled, true);
	web_settings->setAttribute(QWebSettings::JavaEnabled, true);
	web_settings->setAttribute(QWebSettings::PluginsEnabled, true);
	web_settings->setAttribute(QWebSettings::LinksIncludedInFocusChain, true);
	web_settings->setAttribute(QWebSettings::ZoomTextOnly, true);
	//repaint area management
	_size = size;
	_web_page->setViewportSize(_size);
	QObject::connect(_web_page, SIGNAL(repaintRequested(const QRect &)), this, SLOT(_on_repaintRequested(const QRect &)));
	QObject::connect(_web_page, SIGNAL(scrollRequested(int, int, const QRect &)), this, SLOT(_on_scrollRequested(int, int, const QRect &)));	
	connect(_web_page, SIGNAL(loadFinished(bool)), SLOT(_on_load_finished(bool)));
	connect(_web_page, SIGNAL(loadStarted()), SLOT(_on_load_started()));
	QObject::connect(_web_page->mainFrame(), SIGNAL(initialLayoutCompleted()), SLOT(_on_initialLayoutCompleted()));
}

WebPage::~WebPage()
{
#if defined(CYMO_WEB_PAGE_USE_VIEW)
	delete _web_page->view();
	delete _web_page;
#ifdef CYMO_WEB_PAGE_USE_GRAPHICS
	delete _view;
	delete _scene;
#endif
#else
	delete _web_page;
#endif
}

void WebPage::_on_repaintRequested(const QRect& dirtyRect)
{
	_dirty_region |= (dirtyRect & QRect(0, 0, _size.width(), _size.height()));
}

//Gilles Cadet (August 2009)
//HACK: This is not optimized: full repaint.
void WebPage::_on_scrollRequested(int dx, int dy, const QRect& scrollRect)
{
	_dirty_region = QRect(0, 0, _size.width(), _size.height());
}

void WebPage::_resize(QSize size)
{
	if (_size == size) 
		return;
	_size = size;
	_web_page->setViewportSize(_size);
	_dirty_region = QRect(0, 0, _size.width(), _size.height());
}

void WebPage::_paint(Canvas *canvas)
{
	if (_dirty_region.isEmpty())
		return;
	QPainter *painter = canvas->begin_draw();
#if 1
	//rendering options
	painter->setRenderHint(QPainter::Antialiasing, true);
	painter->setRenderHint(QPainter::TextAntialiasing, true);	
#ifdef CYMO_WEB_PAGE_USE_TRANSPARENT_PALETTE
	painter->setCompositionMode(QPainter::CompositionMode_Source);
	//transparent background	
	painter->fillRect(QRect(QPoint(), _size), QColor(0, 0, 0, 0));
#endif
#if 0
	painter->setPen(Qt::red);
	QFont f;
	const int font_size = _size.height() / 10;
	f.setPixelSize(font_size);
	painter->setFont(f);		
	painter->drawText(font_size, font_size + 0 * font_size * 1.2, "width " + qNum(_size.width()));
	painter->drawText(font_size, font_size + 1 * font_size * 1.2, "height " + qNum(_size.height()));
#endif
#ifdef CYMO_WEB_PAGE_USE_VIEW
	_web_page->mainFrame()->render(painter, _dirty_region);
#else
	_web_page->mainFrame()->render(painter, _dirty_region);
#endif
#endif
	if (_has_focus) {
		QPen p;
		p.setWidth(5);
		p.setColor(Qt::blue);
		painter->setPen(p);
		painter->drawLine(0, 2, _size.width(), 2);
		painter->drawLine(0, _size.height()-3, _size.width(), _size.height()-3);
		painter->drawLine(2, 0, 2, _size.height());
		painter->drawLine(_size.width()-3, 0, _size.width()-3, _size.height());
	}
	//_scene->render(painter);
	//_view->render(painter);
	//_scene->render(	
	if (_use_transparent_color) {
		QColor transparent_color(Qt::green), opaque_color(Qt::black);
		canvas->end_draw(&_dirty_region, &transparent_color, &opaque_color);
	}
	else
		canvas->end_draw(&_dirty_region);
	_dirty_region = QRegion();
}

bool WebPage::event(QEvent *event)
{
	switch (event->type()) {
	case WE_ACTIVE:
		{
			ActiveWidgetEvent *active_we = static_cast<ActiveWidgetEvent *>(event);			
			if (active_we->action() == "clear")
				_dirty_region = QRegion();
			else if (active_we->action() == "paint") {				
				const int canvas_id = active_we->keys().value("canvas_id", "-1").toInt();
				Canvas *canvas = CanvasManager::instance()->canvas(canvas_id);
				if (canvas)
					_paint(canvas);
			}
			else if (active_we->action() == "load_html")				
				_web_page->mainFrame()->setHtml(active_we->keys().value("html"), QUrl(active_we->keys().value("base_url")));
				//_web_page->mainFrame()->setHtml(active_we->keys().value("html"));
			else if (active_we->action() == "load_url")				
				_web_page->mainFrame()->setUrl(active_we->keys().value("url"));
			else if (active_we->action() == "set_transparent")				
				_use_transparent_color = active_we->keys().value("transparent", "1").toInt();
			else if (active_we->action() == "zoom_factor")				
				_web_page->mainFrame()->setZoomFactor(active_we->keys().value("factor", "1.0").toFloat());
		}
		break;		
	case QEvent::FocusIn:
		_dirty_region = QRect(0, 0, _size.width(), _size.height());
		_has_focus = true;
		break;
	case QEvent::FocusOut:
		_dirty_region = QRect(0, 0, _size.width(), _size.height());
		_has_focus = false;
		break;
	}
#if defined(CYMO_WEB_PAGE_USE_VIEW)
#ifdef CYMO_WEB_PAGE_USE_GRAPHICS
	return QApplication::sendEvent(_view->viewport(), event);
#else
	return QApplication::sendEvent(_web_view, event);
	//return _web_page->event(event);
#endif
#else
	return _web_page->event(event);
#endif
}

void WebPage::_on_initialLayoutCompleted()
{
	//_web_page->mainFrame()->evaluateJavaScript("document.body.style.backgroundColor = '#000000'");
}

void WebPage::_on_load_finished(bool ok)
{
}

void WebPage::_on_load_started()
{
	//_web_page->mainFrame()->evaluateJavaScript("document.body.style.backgroundColor = '#000000'");
}