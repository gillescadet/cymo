//!Gilles Cadet (August 2009)

#ifndef CYMO_WEB_PAGE
#define CYMO_WEB_PAGE

#include "cymo_precompiler.h"

#include <QObject>
#include <QRect>
#include <QRegion>
#include <QSize>

class QGraphicsScene;
class QGraphicsWebView;
class QWebPage;
class QWebView;

namespace CYMO
{

	class Canvas;
	class WebPageGraphicsView;

	//WebPage
	class WebPage : public QObject
	{
		Q_OBJECT

	public:
		WebPage(QSize size);
		virtual ~WebPage();	

	public:
		QWebPage *page() { return _web_page; }

	protected:	
		bool event(QEvent *event);

	private:		
		void _paint(Canvas *canvas);
		void _resize(QSize size);

	private slots:
		void _on_initialLayoutCompleted();
		void _on_load_finished(bool ok);
		void _on_load_started();
		void _on_repaintRequested(const QRect& dirtyRect);
		void _on_scrollRequested(int dx, int dy, const QRect& scrollRect);

	private:
		bool _is_back;
		QSize _size;
		QRegion _dirty_region;
		//QGraphicsWebView *_web_view;
		QWebView *_web_view;
		QWebPage *_web_page;
		QGraphicsScene *_scene;
		WebPageGraphicsView *_view;
		bool _use_transparent_color;
		bool _has_focus;
	};

}

#endif //CYMO_WEB_PAGE