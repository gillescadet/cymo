//Gilles Cadet (December 2009)

#include "cymo_web_page_controller.h"

#include "ui_cymo_web_page_controller.h"
#include "cymo_canvas.h"
#include "cymo_canvas_manager.h"
#include "cymo_debug.h"
#include "cymo_game_ui_event.h"
#include "cymo_system.h"
#include "cymo_web_page.h"
#include "cymo_world_ui.h"

#include <QMouseEvent>

#include <QPainter>
#include <QWebFrame>
#include <QWebPage>

#include <QFocusEvent>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QScrollBar>

//#define CYMO_WEB_PAGE_CONTROLLER_USE_GRAPHICS

namespace CYMO
{

	//GraphicsView
	class GraphicsView : public QGraphicsView
	{
	public:
		GraphicsView(QGraphicsScene *scene) : QGraphicsView(scene)
		{
		}

	public:
		bool event(QEvent *event)
		{
			//return QWidget::event(event);
			return QGraphicsView::event(event);
			//return viewportEvent(event);
		}
	};

}

using namespace CYMO;

//WebPageControllerWidget

WebPageControllerWidget::WebPageControllerWidget() :
_dirty(true),
_web_page(NULL),
_ui(new Ui_WebPageController)
{
	_ui->setupUi(this);
#ifdef CYMO_DEBUG
	Debug::instance()->set_observer(_ui->urlEdit);
#endif
}

WebPageControllerWidget::~WebPageControllerWidget()
{
	set_web_page(NULL);
	delete _ui;
}

void WebPageControllerWidget::set_web_page(WebPage *web_page)
{
	touch();
	if (_web_page) {
		disconnect(_web_page->page(), 0, this, 0);
		disconnect(_web_page->page()->mainFrame(), 0, this, 0);
	}
	_web_page = web_page;
	_ui->urlEdit->setText("");
	//_ui->infoLabel->setText("");
	_ui->progressBar->setValue(0);
	if (!_web_page)
		return;
	_ui->urlEdit->setText(_web_page->page()->mainFrame()->title());
	//_ui->urlEdit->setText(_web_page->page()->mainFrame()->url().toString());	
	connect(_web_page->page(), SIGNAL(linkHovered(const QString &, const QString &, const QString &)), SLOT(_link_hovered(const QString &, const QString &, const QString &)));
	connect(_web_page->page(), SIGNAL(loadFinished(bool)), SLOT(_load_finished(bool)));
	connect(_web_page->page(), SIGNAL(loadProgress(int)), SLOT(_load_progress(int)));
	connect(_web_page->page(), SIGNAL(loadStarted()), SLOT(_load_started()));
	connect(_web_page->page()->mainFrame(), SIGNAL(titleChanged(const QString &)), SLOT(_title_changed(const QString &)));
	connect(_web_page->page()->mainFrame(), SIGNAL(urlChanged(const QUrl &)), SLOT(_url_changed(const QUrl &)));
	connect(_web_page->page()->mainFrame(), SIGNAL(initialLayoutCompleted()), SLOT(_initial_layout_completed()));
}

void WebPageControllerWidget::on_backButton_clicked()
{

	touch();
	update();
	if (!_web_page)
		return;
#if 0
	_web_page->page()->mainFrame()->evaluateJavaScript("document.body.style.backgroundColor = '#000000'");
#else
	_web_page->page()->triggerAction(QWebPage::Back);
#endif
}

void WebPageControllerWidget::on_goButton_clicked()
{
	touch();
	if (!_web_page)
		return;
	_web_page->page()->mainFrame()->setUrl(QUrl(_ui->urlEdit->text()));
}

void WebPageControllerWidget::on_forwardButton_clicked()
{
	touch();
	if (!_web_page)
		return;
	_web_page->page()->triggerAction(QWebPage::Forward);
}

void WebPageControllerWidget::on_pushButton_clicked()
{
	touch();
	if (!_web_page)
		return;
	_web_page->page()->triggerAction(QWebPage::Forward);
}

void WebPageControllerWidget::_load_finished(bool ok)
{
	//if (ok)
	//	_ui->infoLabel->setText("Load sucessfuly finished");		
	//else
	//	_ui->infoLabel->setText("Load finished on error");

}

void WebPageControllerWidget::_load_progress(int progress)
{
	touch();
	_ui->progressBar->setValue(progress);
}

void WebPageControllerWidget::_load_started()
{
	touch();
	//_ui->infoLabel->setText("Load started...");
}

void WebPageControllerWidget::_title_changed(const QString &title)
{
	touch();
	_ui->urlEdit->setText(title);
}

void WebPageControllerWidget::_url_changed(const QUrl &url)
{
	touch();
	//_ui->urlEdit->setText(url.toString());
}

void WebPageControllerWidget::_initial_layout_completed()
{
	_web_page->page()->mainFrame()->evaluateJavaScript("document.body.style.backgroundColor = '#000000'");
	touch();
}

void WebPageControllerWidget::_link_hovered(const QString &link, const QString &title, const QString &text_content)
{
	touch();
	//if (link.isEmpty())
	//	_ui->infoLabel->setText("");
	//else
	//	_ui->infoLabel->setText(link + " / " + title + " / " + text_content);
}

void WebPageControllerWidget::paintEvent(QPaintEvent *paint_event)
{
	touch();
	QWidget::paintEvent(paint_event);
}

void WebPageControllerWidget::render_children(QPainter *painter)
{
	render(painter, QPoint(), QRegion(), QWidget::RenderFlags(QWidget::DrawChildren));
	_dirty = false;
}

bool WebPageControllerWidget::is_dirty() const
{
	return _dirty;
}

void WebPageControllerWidget::touch()
{
	_dirty = true;
}

//WebPageController

WebPageController::WebPageController() :
_widget(new WebPageControllerWidget),
_web_page(NULL),
_last_draw_state(-1)
{
#ifdef CYMO_WEB_PAGE_CONTROLLER_USE_GRAPHICS
	_scene = new QGraphicsScene;
	_scene->addWidget(_widget);
	_view = new GraphicsView(_scene);
#else
	_widget->move(0, 0);
	_widget->setAttribute(Qt::WA_DontShowOnScreen);
	_widget->show();
#endif
}

WebPageController::~WebPageController()
{
#ifdef CYMO_WEB_PAGE_CONTROLLER_USE_GRAPHICS
	delete _view;
	delete _scene;
#endif
	delete _widget;
}

void WebPageController::_set_web_page(WebPage *web_page)
{
	_web_page = web_page;
	_widget->set_web_page(web_page);
}

void WebPageControllerWidget::set_focus(QWidget *new_focus)
{
	QWidget *current_focus = focusWidget();
	if (current_focus != new_focus) {
		if (current_focus)
			QApplication::sendEvent(current_focus, &QFocusEvent(QEvent::FocusOut));
		if (new_focus) {
			new_focus->setFocus();
			QApplication::sendEvent(new_focus, &QFocusEvent(QEvent::FocusIn));
		}
		else
			setFocus();
	}
}

void WebPageControllerWidget::focus_in()
{
	QWidget *current_focus = focusWidget();
	if (current_focus)
		QApplication::sendEvent(current_focus, &QFocusEvent(QEvent::FocusIn));
	else
		setFocus();
}

void WebPageControllerWidget::focus_out()
{
	QWidget *current_focus = focusWidget();
	if (current_focus)
		QApplication::sendEvent(current_focus, &QFocusEvent(QEvent::FocusOut));
}

bool WebPageController::event(QEvent *event)
{
	switch (event->type()) {
	case WE_ACTIVE:
		{
			ActiveWidgetEvent *active_we = static_cast<ActiveWidgetEvent *>(event);
			if (active_we->action() == "paint") {				
				int canvas_id = active_we->keys().value("canvas_id", "-1").toInt();
				Canvas *canvas = CanvasManager::instance()->canvas(canvas_id);
				if (canvas) {
					if (canvas->size() != _widget->size()) {						
#ifdef CYMO_WEB_PAGE_CONTROLLER_USE_GRAPHICS
						_widget->resize(canvas->size());
						_view->move(0, 0);
						_view->resize(canvas->size());
						_view->horizontalScrollBar()->hide();
						_view->verticalScrollBar()->hide();
#if 1
						_view->setAttribute(Qt::WA_DontShowOnScreen);
						//_view->ensurePolished();
						//_view->show();
#else
						_view->show();
#endif
#else

#endif
					}
					_paint(canvas);
				}
			}
			else if (active_we->action() == "set_web_page") {
				const QString &web_page_name = active_we->keys().value("web_page");
				WebPage *web_page = static_cast<WebPage *>(WorldUI::instance()->_widget(web_page_name));
				_set_web_page(web_page);
				//Debug::instance()->set_observer(web_page);
			}
		}
		break;	
	case QEvent::FocusIn:
		_widget->focus_in();
		break;
	case QEvent::FocusOut:
		_widget->focus_out();
		break;
	case QEvent::MouseButtonDblClick:
	case QEvent::MouseButtonPress:
	case QEvent::MouseButtonRelease:
	case QEvent::MouseMove:
		{
			QMouseEvent *incoming_event = static_cast<QMouseEvent *>(event);			
#ifdef CYMO_WEB_PAGE_CONTROLLER_USE_GRAPHICS			
			QMouseEvent new_event(event->type(), 
				incoming_event->pos(), 
				//_view->viewport()->mapToGlobal(incoming_event->pos()), 
				incoming_event->pos(), 
				incoming_event->button(), incoming_event->buttons(), incoming_event->modifiers());
			return QApplication::sendEvent(_view->viewport(), &new_event);
#else			
			QWidget *child = _widget->childAt(incoming_event->pos());
			if (child) {			
				if (event->type() == QEvent::MouseButtonPress)
					_widget->set_focus(child);
				QPoint child_pos = child->mapFromGlobal(_widget->mapToGlobal(incoming_event->pos()));	
				QMouseEvent new_event(event->type(), child_pos, child_pos, incoming_event->button(), incoming_event->buttons(), incoming_event->modifiers());
				return QApplication::sendEvent(child, &new_event);
			}
			return QApplication::sendEvent(_widget, incoming_event);
#endif
		}
		break;
	case QEvent::KeyPress:
	case QEvent::KeyRelease:
		{
#ifdef CYMO_WEB_PAGE_CONTROLLER_USE_GRAPHICS			
#else	
			if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape) {
				_widget->set_focus(NULL);
				return true;
			}
			QWidget *child = _widget->focusWidget();
			if (child)
				return QApplication::sendEvent(child, event);
			return QApplication::sendEvent(_widget, event);
#endif
		}
		break;
	default:
#ifdef CYMO_WEB_PAGE_CONTROLLER_USE_GRAPHICS
		return QApplication::sendEvent(_view->viewport(), event);
#else
		return QApplication::sendEvent(_widget, event);
#endif
		//return QApplication::sendEvent(_view->viewport(), event);
		//return _view->event(event);
	}
	return true;
}

void WebPageController::_paint(Canvas *canvas)
{
	int draw_state = (sys->elapsed_time() / 1000) % 2;
	if (draw_state == _last_draw_state && !_widget->is_dirty())
		return;	
	QPainter *painter = canvas->begin_draw();
	if (canvas->size().width() != _widget->size().width() || canvas->size().height() != _widget->size().height()) {
		const float sx = (float)canvas->size().width() / _widget->size().width();
		const float sy = (float)canvas->size().height() / _widget->size().height();
		painter->setTransform(QTransform::fromScale(sx, sy));
	}
#if 1
	//rendering options
	painter->setRenderHint(QPainter::Antialiasing, true);
	painter->setRenderHint(QPainter::TextAntialiasing, true);
	painter->setCompositionMode(QPainter::CompositionMode_Source);
#if 1
	//transparent background
	painter->fillRect(QRect(QPoint(), _widget->size()), QColor(0, 0, 0, 0));
#if 1
	if (draw_state) {
		//round rect
		painter->setBrush(QColor(0, 0, 0, 0));
		QPen p;
		p.setColor(Qt::red);
		p.setWidth(5);
		painter->setPen(p);
		painter->drawRoundedRect(QRect(2, 2, _widget->size().width()-4, _widget->size().height()-4), 8, 8);
	}
#endif
#endif
#endif
#ifdef CYMO_WEB_PAGE_CONTROLLER_USE_GRAPHICS
	_scene->render(painter);
#else
	_last_draw_state = draw_state;
	_widget->render_children(painter);
#endif
	canvas->end_draw();
}