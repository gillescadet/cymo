//!Gilles Cadet (August 2009)

#include "cymo_web_view.h"
#include "cymo_web_page.h"

using namespace CYMO;

//WebView

WebView::WebView(QWidget *parent) : QWebView(parent), 
_page(new WebPage(this))
{
	setPage(_page);
}

WebView::~WebView()
{
}