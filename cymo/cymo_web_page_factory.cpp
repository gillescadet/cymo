//Gilles Cadet (August 2009)

#include "cymo_web_page_factory.h"
#include "cymo_web_page.h"

#include <QWebFrame>

using namespace CYMO;

//WebPageFactory

WebPageFactory *WebPageFactory::_instance = NULL;

WebPageFactory::WebPageFactory()
{	
	moveToThread(this);							
	QObject::connect(
		this, SIGNAL(_create_web_page(WebPage **, QSize)), 
		this, SLOT(_on_create_web_page(WebPage **, QSize)));
	QObject::connect(
		this, SIGNAL(_destroy_web_page(WebPage *)), 
		this, SLOT(_on_destroy_web_page(WebPage *)));
	QObject::connect(
		this, SIGNAL(_load_url(WebPage *, const QString &)), 
		this, SLOT(_on_load_url(WebPage *, const QString &)));
	start();
}

WebPageFactory::~WebPageFactory()
{
	QMutexLocker l(&_mutex);
	for (int i = 0; i < _pages.size(); i++)
		delete _pages[i];	
	quit();
	wait(2000);
	_instance = NULL;			
}

WebPageFactory *WebPageFactory::instance()
{
	if (!_instance) _instance = new WebPageFactory;
	return _instance;
}

WebPage *WebPageFactory::create_web_page(QSize size)
{
	WebPage *wp = NULL;
	emit _create_web_page(&wp, size);
	QMutexLocker l(&_mutex);
	_wep_page_created.wait(&_mutex);		
	_pages.append(wp);
	return wp;
}

void WebPageFactory::destroy_web_page(WebPage *wp)
{
	QMutexLocker l(&_mutex);
	int id = _pages.indexOf(wp);
	if (id >= 0) _pages.remove(id);
	emit _destroy_web_page(wp);
}

void WebPageFactory::load_url(WebPage *wp, const QString &url)
{
	emit _load_url(wp, url);
}

void WebPageFactory::timerEvent(QTimerEvent *event)
{			
	int i = 0;
	while (1) {
		QMutexLocker l(&_mutex);
		if (i >= _pages.size()) 
			break;
		_pages[i]->repaint();			
		i++;
	}
}

void WebPageFactory::_on_create_web_page(WebPage **pwp, QSize size) 
{
	*pwp = new WebPage(size);
	_wep_page_created.wakeAll();
}

void WebPageFactory::_on_destroy_web_page(WebPage *wp) 
{
	delete wp;
}

void WebPageFactory::_on_load_url(WebPage *wp, const QString &url)
{
	wp->mainFrame()->setUrl(QUrl(url));
}

void WebPageFactory::run()
{
	startTimer(20);
	exec();
}

