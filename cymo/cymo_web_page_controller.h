//Gilles Cadet (December 2009)

#ifndef CYMO_WEB_PAGE_CONTROLLER_H
#define CYMO_WEB_PAGE_CONTROLLER_H

#include "cymo_precompiler.h"

#include <QUrl>
#include <QWidget>

class QGraphicsProxyWidget;
class QGraphicsScene;
class Ui_WebPageController;	

namespace CYMO
{

	class Canvas;
	class GraphicsView;
	class WebPage;

	///WebPageControllerWidget
	class WebPageControllerWidget : public QWidget
	{

		Q_OBJECT

	public:
		WebPageControllerWidget();
		virtual ~WebPageControllerWidget();	

	public:
		void focus_in();
		void focus_out();
		void set_focus(QWidget *new_focus);
		void set_web_page(WebPage *web_page);		

	public:
		bool is_dirty() const;		
		void render_children(QPainter *painter);
		void touch();

	public slots:
		void on_backButton_clicked();
		void on_goButton_clicked();
		void on_forwardButton_clicked();
		void on_pushButton_clicked();

	protected:
		void paintEvent(QPaintEvent *paint_event);

	private slots:
		void _initial_layout_completed();
		void _link_hovered(const QString &link, const QString &title, const QString &text_content);
		void _load_finished(bool ok);
		void _load_progress(int progress);
		void _load_started();
		void _title_changed(const QString &title);
		void _url_changed(const QUrl &url);	

	private:
		WebPage *_web_page;
		Ui_WebPageController *_ui;
		bool _dirty;

	};

	//WebPageController
	class WebPageController : public QObject
	{

		Q_OBJECT

	public:
		WebPageController();
		virtual ~WebPageController();	

	protected:	
		bool event(QEvent *event);

	private:
		void _paint(Canvas *canvas);		
		void _set_web_page(WebPage *web_page);

	private:
		WebPageControllerWidget *_widget;
		WebPage *_web_page;
		QGraphicsScene *_scene;
		GraphicsView *_view;
		int _last_draw_state;

	};

}

#endif //CYMO_WEB_PAGE_CONTROLLER_H