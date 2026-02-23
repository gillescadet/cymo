//Gilles Cadet (March 2010)

#ifndef CYMO_WEB_PAGE_DELEGATE_H
#define CYMO_WEB_PAGE_DELEGATE_H

#include "cymo_precompiler.h"

#include <QSize>
#include <QString>

namespace CYMO
{

	class MediaFrame;

	//WebPageDelegate
	class WebPageDelegate
	{
	public:
		void clear();
		const QString &name() const { return _name; }
		void load_html(const QByteArray &data);
		void load_url(const QString &url);
		QSize size() const { return _web_page_size; }

	public:
		MediaFrame *get_next_frame();
		void update(float delta_time);

	private:
		WebPageDelegate(const QString &name, QSize web_page_size);
		virtual ~WebPageDelegate();

	private:
		const QString _name;
		int _canvas_id;
		QSize _web_page_size;
		float _repaint_time;
		float _repaint_delay;

		friend class DelegateManager;
	};

}

#endif //CYMO_WEB_PAGE_DELEGATE_H