#include <QtGui/QApplication>

#include <QDebug>
#include <QImage>
#include <QObject>
#include <QTime>
#include <QUrl>
#include <QStack>
#include <QString>
#include <QWebFrame>
#include <QWebPage>
//#include <QWebCore>
#include <QPainter>
#include <QPaintEvent>
#include <QThread>
#include <QMutex>

#define WIDTH 256

#define NO_THREAD

class QImageWidget : public QWidget
{

public:
	QImageWidget() : QWidget(NULL), image(WIDTH, WIDTH, QImage::Format_ARGB32)
	{
		move(800, 0);
		resize(WIDTH, WIDTH);
	}
	~QImageWidget()
	{
	}

protected:
	void paintEvent(QPaintEvent *event)
	{
		QPainter painter(this);
		painter.drawImage(QPoint(), image);
	}

public:
	QImage image;

};

class WebPage : public QWebPage
{
public:
	WebPage() :
	  image_back(WIDTH, WIDTH, QImage::Format_ARGB32),
		  image_front(WIDTH, WIDTH, QImage::Format_ARGB32)
	  {
	  }

	  ~WebPage() 
	  {
	  }

	  void update()
	  {		
		  QPainter painter(&image_back);
		  setViewportSize(image_back.size());
		  mainFrame()->render(&painter);
		  QMutexLocker lock(&mutex);
		  image_front = image_back.copy();	
	  }

	  bool event(QEvent * event)
	  {
		  if (event->type() == static_cast<QEvent::Type>(QEvent::User+1)) {
			  if (!url_to_load.isEmpty()) {
				  mainFrame()->setUrl(QUrl(url_to_load));
				  url_to_load = "";
			  }
			  update();
			  return true;
		  }
		  return QWebPage::event(event);
	  }

	  void load_url(const QUrl &url)
	  {
		  url_to_load = url.toString();
#if defined(NO_THREAD)
		  if (!url_to_load.isEmpty()) 			  
			  mainFrame()->setUrl(QUrl(url_to_load));
#endif
	  }


public:
	QImage image_back, image_front;
	QMutex mutex;
	QString url_to_load;
};

class WebPageThread : public QThread	
{
public:
	WebPageThread()
	{
		page = NULL;
#if defined(NO_THREAD)
		page = new WebPage;
#endif
		moveToThread(this);
	}

	~WebPageThread() 
	{
	}

	void timerEvent(QTimerEvent *event)
	{
#if !defined(NO_THREAD)
		if (!page) 
			page = new WebPage;
		//page->event(NULL);
		QEvent update_event(static_cast<QEvent::Type>(QEvent::User+1));
		QCoreApplication::sendEvent(page, &update_event);
#endif
	}

	void run()
	{
		startTimer(50);		
		exec();
	}


public:
	WebPage *page;
};

class Application : public QApplication
{

	Q_OBJECT

public:
	Application(int &argc, char **argv) : QApplication(argc, argv)
	{		
		_page_thread = NULL;
		urls.push("http://www.facebook.fr");
		urls.push("http://www.mappy.fr");
		urls.push("http://www.google.fr");		
		urls.push("http://www.microsoft.com");		
		urls.push("http://www.youtube.com");		
		processing = false;		
	}

	~Application()
	{
	}

	void init_web_core()
	{
		//static QWebCore web_core;
	}

	void initialise()
	{
		init_web_core();
		connect(page(), SIGNAL(loadStarted()), this, SLOT(loadStarted()), Qt::QueuedConnection);
		connect(page(), SIGNAL(loadFinished(bool)), this, SLOT(loadFinished(bool)), Qt::QueuedConnection);
		connect(page(), SIGNAL(loadProgress(int)), this, SLOT(loadProgress(int)), Qt::QueuedConnection);
		image_widget.show();
		startTimer(1);
	}

protected:
	void timerEvent(QTimerEvent *event)
	{
		if (!processing) start_next();
	}

	private slots:
		void loadStarted()
		{
			time.start();
			qDebug() << current_url << "=> Load started";
		}

		void loadFinished(bool ok)
		{
			qDebug() << current_url << "=> Load finished in" << time.elapsed() << "ms";
			processing = false;
		}

		void loadProgress(int progress)
		{
			if (progress >= progress_to) {
				qDebug() << current_url << "=> Load progression " << progress << "%";
				progress_to += 10;
				render();
			}
		}

		void render()
		{
			QTime render_time;
			render_time.start();		
			QMutexLocker lock(&_page_thread->page->mutex);
			image_widget.image = _page_thread->page->image_front.copy();
			image_widget.update();
			//processEvents();
			qDebug() << current_url << "=> Render time in" << render_time.elapsed() << "ms";		
		}

		void start_next()
		{
			if (urls.isEmpty()) {
				_page_thread->quit();
				_page_thread->wait(1);
				quit();
				return;
			}
			current_url = urls.pop();
			progress_to = 10;
			//page()->mainFrame()->setUrl(QUrl(current_url));
			_page_thread->page->load_url(QUrl(current_url));
			processing = true;
		}

		QWebPage *page()
		{
			if (!_page_thread) {
				_page_thread = new WebPageThread();
				_page_thread->start();
				//QEvent *update_event = new QEvent(static_cast<QEvent::Type>(QEvent::User+1));
				//postEvent(_page_thread, update_event);				
				while (!_page_thread->page);				
			}
			return _page_thread->page;
		}

private:
	QTime time;	
	QStack<QString> urls;
	QString current_url;
	int progress_to;
	bool processing;
	QImageWidget image_widget;
	WebPageThread *_page_thread;
};