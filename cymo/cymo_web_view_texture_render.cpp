//Gilles Cadet (August 2009)

#include "cymo_web_view_texture_render.h"
#include "cymo_web_page.h"
#include "cymo_float_event.h"

#include <QThread>
#include <QWebFrame>

namespace CYMO
{

	//WebViewTextureRenderThread
	class WebViewTextureRenderThread : public QThread
	{
	public:
		WebViewTextureRenderThread(WebViewTextureRender *web_view) : _finished(false), _web_view(web_view) 
		{
		}

		~WebViewTextureRenderThread()
		{
			_finished = true;
			wait(2000); //wait up to 2 seconds
		}

	protected:
		void run()
		{
			while (!_finished) { //update page contents at 20 Hz
				_web_view->_draw();
				usleep(50000);
			}
		}


	private:
		WebViewTextureRender *_web_view;
		volatile int _finished;
	};

}

using namespace CYMO;

//WebViewTextureRender
WebViewTextureRender::WebViewTextureRender(const QString &tex_name, QSize size) : WebView()
{
	setAttribute(Qt::WA_DontShowOnScreen);
	ensurePolished();
	setAttribute(Qt::WA_QuitOnClose, false);
	resize(size);
	_texture = new OgreTextureRender(tex_name, size);
	QObject::connect(web_page(), SIGNAL(repaintRequested(const QRect &)), this, SLOT(repaintRequested(const QRect &)));
	QObject::connect(web_page(), SIGNAL(scrollRequested(int, int, const QRect &)), this, SLOT(scrollRequested(int, int, const QRect &)));
	_thread = new WebViewTextureRenderThread(this);
	_thread->start();
}

WebViewTextureRender::~WebViewTextureRender()
{
	delete _thread;
	delete _texture;
}

const QString &WebViewTextureRender::texture_name() const
{
	return _texture->texture_name();
}

void WebViewTextureRender::render()
{
	_texture->render();
}

void WebViewTextureRender::_draw()
{
	if (!_dirty_region.numRects()) return;
	QPainter *painter = _texture->begin_draw();
	//WebView::render(painter, QPoint(), _dirty_region, 0);
	QRect screen_rect(0, 0, size().width(), size().height());
	//WebView::render(painter, QPoint(), QRegion(screen_rect), 0);
	web_page()->mainFrame()->render(painter, QRegion(screen_rect));
	_texture->end_draw(_dirty_region);
	_dirty_region = QRegion();
}

bool WebViewTextureRender::event(QEvent *event)
{
	event->accept();
	switch (event->type()) {
case QEvent::MouseButtonPress:
case QEvent::MouseButtonRelease:		
case QEvent::MouseButtonDblClick:
case QEvent::MouseMove:
	{
		MouseFloatEvent *fev = (MouseFloatEvent *)event;
		QPoint new_pos(size().width() * fev->posF().x(), size().height() * fev->posF().y());
		QMouseEvent new_event(event->type(), new_pos, new_pos, fev->button(), fev->buttons(), 0);
		return WebView::event(&new_event);
	}
case QEvent::Wheel:
	{
		WheelFloatEvent *fev = (WheelFloatEvent *)event;
		QPoint new_pos(size().width() * fev->posF().x(), size().height() * fev->posF().y());
		QWheelEvent new_event(new_pos, fev->delta(), fev->buttons(), 0, fev->orientation());
		return WebView::event(&new_event);
	}
	}
	return WebView::event(event);
}

void WebViewTextureRender::paintEvent(QPaintEvent *event)
{
	WebView::paintEvent(event);
}

void WebViewTextureRender::repaintRequested(const QRect& dirtyRect)
{
	QRect screen_rect(0, 0, size().width(), size().height());
	_dirty_region |= (dirtyRect & screen_rect);	
}

//Gilles Cadet (August 2009): WARNING! This is not optimized: full repaint.
void WebViewTextureRender::scrollRequested(int dx, int dy, const QRect& scrollRect)
{
	QRect screen_rect(0, 0, size().width(), size().height());
	_dirty_region = screen_rect;
}
