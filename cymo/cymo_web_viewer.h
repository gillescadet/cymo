//!Gilles Cadet (August 2009)

#ifndef CYMO_WEB_VIEWER
#define CYMO_WEB_VIEWER

#include "cymo_precompiler.h"
#include "ui_cymo_web_viewer.h"

namespace CYMO
{
	class WebPage;

	//WebViewer
	class WebViewer : public QDialog, public Ui::WebViewer
	{
		Q_OBJECT

	public:
		WebViewer(QWidget *parent = 0);
		virtual ~WebViewer();

	public slots:
		void on_buttonURL_clicked();

		void stat_updated(int elapsed_time, int min_elapsed_time, int max_elapsed_time, int render_count);

		void contentsChanged();
		void databaseQuotaExceeded(QWebFrame* frame, QString databaseName);
		void downloadRequested(const QNetworkRequest &request);
		void iconChanged();
		void frameCreated(QWebFrame *frame);
		void geometryChangeRequested(const QRect& geom);
		void linkClicked(const QUrl &url);
		void linkHovered(const QString &link, const QString &title, const QString &textContent);			
		void loadFinished(bool ok);
		void loadProgress(int progress);
		void loadStarted();
		void menuBarVisibilityChangeRequested(bool visible);
		void microFocusChanged();
		void printRequested(QWebFrame *frame);
		void repaintRequested(const QRect& dirtyRect);
		void repaintRequestedWidget(const QRect& dirtyRect);
		void restoreFrameStateRequested(QWebFrame* frame);
		void saveFrameStateRequested(QWebFrame* frame, QWebHistoryItem* item);
		void scrollRequested(int dx, int dy, const QRect& scrollViewRect);
		void selectionChanged();		
		void statusBarMessage(const QString& text);
		void statusBarVisibilityChangeRequested(bool visible);
		void titleChanged(const QString & title);
		void toolBarVisibilityChangeRequested(bool visible);
		void unsupportedContent(QNetworkReply *reply);
		void urlChanged(const QUrl & url);						
		void windowCloseRequested();		

	public:
		void connect(WebPage *web_page);

	private:
		void _trace(const QString &line);

	private:
		WebPage *_web_page;
		QString _last_line;
		int _line_count;
	};

}

#endif //CYMO_WEB_VIEWER