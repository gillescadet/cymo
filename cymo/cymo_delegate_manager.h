//Gilles Cadet (March 2010)

#ifndef CYMO_DELEGATE_MANAGER_H
#define CYMO_DELEGATE_MANAGER_H

#include "cymo_precompiler.h"

#include "cymo_singleton.h"

#include <QLinkedList>
#include <QSize>
#include <QVector>

namespace CYMO
{
	class WebPageDelegate;

	//DelegateManager
	class DelegateManager : public Singleton<DelegateManager>
	{
	public:
		WebPageDelegate *get_web_page(QSize web_page_size);
		void release_web_page(WebPageDelegate *web_page_delegate);

	private:
		DelegateManager();
		virtual ~DelegateManager();

	private:
		QVector<WebPageDelegate *> _delegates;
		QLinkedList<WebPageDelegate *> _free_delegates;

		friend Singleton<DelegateManager>;
	};

}

#endif //CYMO_DELEGATE_MANAGER_H