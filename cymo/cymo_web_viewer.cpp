//!Gilles Cadet (August 2009)

#include "cymo_web_viewer.h"
#include "cymo_web_page.h"

#include <QWebFrame>
#include <QNetworkReply>
#include <QWebHistoryItem>

using namespace CYMO;

WebViewer::WebViewer(QWidget *parent) : QDialog(parent)
{
	setupUi(this);
	_web_page = NULL;
	_last_line = "";
	_line_count = 0;	
}

WebViewer::~WebViewer()
{
}

void WebViewer::on_buttonURL_clicked()
{
	webView->setUrl(QUrl(editURL->text()));
	_web_page->mainFrame()->setUrl(QUrl(editURL->text()));
}

void WebViewer::iconChanged()
{
	_trace("Icon Changed: (void)");
}

void WebViewer::linkClicked ( const QUrl & url )
{
	editURL->setText(url.toString());
	_trace("Link Clicked: " + url.toString());
}

void WebViewer::loadFinished ( bool ok )
{
	_trace("Load Finished: " + ok);
}

void WebViewer::loadProgress ( int progress )
{
	progressBar->setValue(progress);
}

void WebViewer::loadStarted ()
{
	_trace("Load Started: (void)");
}

void WebViewer::selectionChanged ()
{
	_trace("Selection Changed: (void)");
}

void WebViewer::statusBarMessage ( const QString & text )
{	
	labelStatus->setText(text);
	_trace("Status Bar Message: " + text);
}

void WebViewer::titleChanged ( const QString & title )
{
	setWindowTitle(title);
	_trace("Title Changed: " + title);
}

void WebViewer::urlChanged ( const QUrl & url )
{
	editURL->setText(url.toString());
	_trace("URL Changed: " + url.toString());
}

void WebViewer::linkHovered(const QString &link, const QString &title, const QString &textContent)
{
	_trace("Link Hovered: " + link + "(title: " + title + ", content: " + textContent + ")");
}

void WebViewer::frameCreated(QWebFrame *frame)
{
	_trace("Frame created: (void)");
}

void WebViewer::geometryChangeRequested(const QRect& geom)
{
	QLocale l;
	_trace("Geometry Change Requested: "\
		"p1 (" + l.toString(geom.bottomLeft().x()) + ", " + l.toString(geom.bottomLeft().y()) + ") " \
		"p2 (" + l.toString(geom.topRight().x()) + ", " + l.toString(geom.topRight().y()) + ")");
}

void WebViewer::repaintRequested(const QRect& dirtyRect)
{
	QLocale l;
	_trace("Repaint requested: " \
		"p1 (" + l.toString(dirtyRect.bottomLeft().x()) + ", " + l.toString(dirtyRect.bottomLeft().y()) + ") " \
		"p2 (" + l.toString(dirtyRect.topRight().x()) + ", " + l.toString(dirtyRect.topRight().y()) + ")");
}

void WebViewer::repaintRequestedWidget(const QRect& dirtyRect)
{
	QLocale l;
	_trace("Repaint requested Widget: " \
		"p1 (" + l.toString(dirtyRect.bottomLeft().x()) + ", " + l.toString(dirtyRect.bottomLeft().y()) + ") " \
		"p2 (" + l.toString(dirtyRect.topRight().x()) + ", " + l.toString(dirtyRect.topRight().y()) + ")");
}

void WebViewer::scrollRequested(int dx, int dy, const QRect& scrollViewRect)
{
	QLocale l;
	_trace("Scroll requested: " \
		"d (" + l.toString(dx) + ", " + l.toString(dy) + " " \
		"p1 (" + l.toString(scrollViewRect.bottomLeft().x()) + ", " + l.toString(scrollViewRect.bottomLeft().y()) + ") " \
		"p2 (" + l.toString(scrollViewRect.topRight().x()) + ", " + l.toString(scrollViewRect.topRight().y()) + ")");
}

void WebViewer::windowCloseRequested()
{
	_trace("Window Close Requested: (void)");
}

void WebViewer::printRequested(QWebFrame *frame)
{
	_trace("Print Requested: (void)");
}

void WebViewer::toolBarVisibilityChangeRequested(bool visible)
{
	QLocale l;
	_trace("Tool Bar Visibility Change Requested: " + l.toString(visible));
}

void WebViewer::statusBarVisibilityChangeRequested(bool visible)
{
	QLocale l;
	_trace("Status Bar Visibility Change Requested: " + l.toString(visible));
}

void WebViewer::menuBarVisibilityChangeRequested(bool visible)
{
	QLocale l;
	_trace("Meneu Bar Visibility Change Requested: " + l.toString(visible));
}

void WebViewer::unsupportedContent(QNetworkReply *reply)
{
	_trace("Unsupported Content: " + reply->url().toString());
}

void WebViewer::downloadRequested(const QNetworkRequest &request)
{
	_trace("Download Requested: " + request.url().toString());
}

void WebViewer::microFocusChanged()
{
	_trace("Micro Focus Changed: (void)");
}

void WebViewer::contentsChanged()
{
	_trace("Contents Changed: (void)");
}

void WebViewer::databaseQuotaExceeded(QWebFrame* frame, QString databaseName)
{
	_trace("Database Quota Contents Exceeded: " + databaseName);
}

void WebViewer::saveFrameStateRequested(QWebFrame* frame, QWebHistoryItem* item)
{
	_trace("Save Frame State Requested: " + item->url().toString());
}

void WebViewer::restoreFrameStateRequested(QWebFrame* frame)
{
	_trace("Restore Frame State Requested: (void)");
}

void WebViewer::stat_updated(int elapsed_time, int min_elapsed_time, int max_elapsed_time, int render_count)
{
	QLocale l;
	_trace("Render timing (" + l.toString(render_count) + " updates): " \
		"ave " + l.toString(elapsed_time / render_count) + " ms, " \
		"min " + l.toString(min_elapsed_time) + " ms, " \
		"max " + l.toString(max_elapsed_time) + " ms");
}

void WebViewer::connect(WebPage *web_page)
{
	_web_page = web_page;
	QObject::connect(web_page, SIGNAL(loadStarted()), this , SLOT(loadStarted()));
	QObject::connect(web_page, SIGNAL(loadProgress(int)), this , SLOT(loadProgress(int)));
	QObject::connect(web_page, SIGNAL(loadFinished(bool)), this , SLOT(loadFinished(bool)));
	
	QObject::connect(web_page, SIGNAL(linkClicked(const QUrl &)), this , SLOT(linkClicked(const QUrl &)));
	QObject::connect(webView->page(), SIGNAL(linkClicked(const QUrl &)), this , SLOT(linkClicked(const QUrl &)));
	
	QObject::connect(web_page, SIGNAL(repaintRequested(const QRect&)), this, SLOT(repaintRequested(const QRect&)));
	
	QObject::connect(web_page, SIGNAL(linkHovered(const QString &, const QString &, const QString &)), SLOT(linkHovered(const QString &, const QString &, const QString &)));
	QObject::connect(webView->page(), SIGNAL(linkHovered(const QString &, const QString &, const QString &)), SLOT(linkHovered(const QString &, const QString &, const QString &)));
	
	QObject::connect(web_page, SIGNAL(statusBarMessage(const QString&)), SLOT(statusBarMessage(const QString&)));
	QObject::connect(web_page, SIGNAL(selectionChanged()), SLOT(selectionChanged()));
	QObject::connect(web_page, SIGNAL(frameCreated(QWebFrame *)), SLOT(frameCreated(QWebFrame *)));
	QObject::connect(web_page, SIGNAL(geometryChangeRequested(const QRect &)), SLOT(geometryChangeRequested(const QRect &)));
	QObject::connect(web_page, SIGNAL(repaintRequested(const QRect &)), SLOT(repaintRequested(const QRect &)));
	QObject::connect(web_page, SIGNAL(scrollRequested(int, int, const QRect &)), SLOT(scrollRequested(int, int, const QRect &)));
	QObject::connect(web_page, SIGNAL(windowCloseRequested()), SLOT(windowCloseRequested()));
	QObject::connect(web_page, SIGNAL(printRequested(QWebFrame *)), SLOT(printRequested(QWebFrame *)));
	QObject::connect(web_page, SIGNAL(toolBarVisibilityChangeRequested(bool)), SLOT(toolBarVisibilityChangeRequested(bool)));
	QObject::connect(web_page, SIGNAL(statusBarVisibilityChangeRequested(bool)), SLOT(statusBarVisibilityChangeRequested(bool)));
	QObject::connect(web_page, SIGNAL(menuBarVisibilityChangeRequested(bool)), SLOT(menuBarVisibilityChangeRequested(bool)));
	QObject::connect(web_page, SIGNAL(unsupportedContent(QNetworkReply *)), SLOT(unsupportedContent(QNetworkReply *)));
	QObject::connect(web_page, SIGNAL(downloadRequested(const QNetworkRequest &)), SLOT(downloadRequested(const QNetworkRequest &)));
	QObject::connect(web_page, SIGNAL(microFocusChanged()), SLOT(microFocusChanged()));
	QObject::connect(web_page, SIGNAL(contentsChanged()), SLOT(contentsChanged()));
	QObject::connect(web_page, SIGNAL(databaseQuotaExceeded(QWebFrame *, QString)), SLOT(databaseQuotaExceeded(QWebFrame *, QString)));
	QObject::connect(web_page, SIGNAL(saveFrameStateRequested(QWebFrame *, QWebHistoryItem *)), SLOT(saveFrameStateRequested(QWebFrame *, QWebHistoryItem *)));
	QObject::connect(web_page, SIGNAL(restoreFrameStateRequested(QWebFrame *)), SLOT(restoreFrameStateRequested(QWebFrame *)));

	QWebFrame *mainFrame = web_page->mainFrame();
	QObject::connect(mainFrame, SIGNAL(titleChanged(const QString&)), this, SIGNAL(titleChanged(const QString&)));
	QObject::connect(mainFrame, SIGNAL(iconChanged()), this, SIGNAL(iconChanged()));
	QObject::connect(mainFrame, SIGNAL(urlChanged(const QUrl &)), this, SIGNAL(urlChanged(const QUrl &)));
}

void WebViewer::_trace(const QString &line)
{
	if (line == _last_line) {
		_line_count++;
		memo->undo();
		QLocale l;
		memo->append(line + " [" + l.toString(_line_count) + "]");
	}
	else {
		_last_line = line;
		_line_count = 1;
		memo->append(line);
	}
}