//Gilles Cadet (August 2009)

#ifndef CYMO_WEB_PAGE_FACTORY_H
#define CYMO_WEB_PAGE_FACTORY_H

#include "cymo_precompiler.h"

#include <QMutex>
#include <QSize>
#include <QThread>
#include <QVector>
#include <QWaitCondition>
//#include <QWebCore>

namespace CYMO
{
	
	class WebPage;

	//WebPageFactory
	class WebPageFactory : public QThread
	{

		Q_OBJECT

	public:
		WebPageFactory();
		~WebPageFactory();

	public:
		static WebPageFactory *instance();

	public:
		WebPage *create_web_page(QSize size);
		void destroy_web_page(WebPage *wp);
		void load_url(WebPage *wp, const QString &url);

	protected: //overriden from QObject
		void run();
		void timerEvent(QTimerEvent *event);		

	signals:
		void _create_web_page(WebPage **pwp, QSize size);
		void _destroy_web_page(WebPage *wp);
		void _load_url(WebPage *wp, const QString &url);

	private slots:
		void _on_create_web_page(WebPage **pwp, QSize size);
		void _on_destroy_web_page(WebPage *pwp);
		void _on_load_url(WebPage *wp, const QString &url);		

	private:		
		static WebPageFactory *_instance;

	private:
		//QWebCore _web_core;	
		QVector<WebPage *> _pages;
		QMutex _mutex;
		QWaitCondition _wep_page_created;
	};

}

#endif //CYMO_WEB_PAGE_FACTORY_H