//Gilles Cadet (March 2010)

#include "cymo_delegate_manager.h"

#include "cymo_web_page_delegate.h"

#include <QString>

using namespace CYMO;

template<>
DelegateManager *Singleton<DelegateManager>::_instance = NULL;

DelegateManager::DelegateManager()
{
}

DelegateManager::~DelegateManager()
{
	for (int i = 0; i < _delegates.size(); i++)
		delete _delegates[i];
}

WebPageDelegate *DelegateManager::get_web_page(QSize web_page_size)
{
	for (QLinkedList<WebPageDelegate *>::iterator it = _free_delegates.begin(); it != _free_delegates.end(); it++) {
		WebPageDelegate *web_page_delegate = *it;
		if (web_page_delegate->size() == web_page_size) {
			_free_delegates.erase(it);
			return web_page_delegate;
		}
	}
	WebPageDelegate *web_page_delegate = new WebPageDelegate("web_page_delegate_#" + qNum(_delegates.size()), web_page_size);
	_delegates.append(web_page_delegate);
	return web_page_delegate;
}

void DelegateManager::release_web_page(WebPageDelegate *web_page_delegate)
{
	_free_delegates.append(web_page_delegate);
	web_page_delegate->clear();
}
