//!Gilles Cadet (August 2009)

#ifndef CYMO_WEB_VIEW
#define CYMO_WEB_VIEW

#include "cymo_precompiler.h"

#include <QWebView>

namespace CYMO
{
	class WebPage;

	class WebView : public QWebView
	{
		Q_OBJECT

	public:
		WebView(QWidget *parent = 0);
		virtual ~WebView();
	
	public:
		WebPage *web_page() { return _page; }
	
	private:
		WebPage *_page;

	};

}

#endif //CYMO_WEB_VIEW