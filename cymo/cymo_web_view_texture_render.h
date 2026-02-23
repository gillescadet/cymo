//Gilles Cadet (August 2009)

#ifndef CYMO_WEB_VIEW_TEXTURE_RENDER_H
#define CYMO_WEB_VIEW_TEXTURE_RENDER_H

#include "cymo_precompiler.h"
#include "cymo_ogre_texture_render.h"
#include "cymo_web_view.h"

namespace CYMO
{

	class WebViewTextureRenderThread;

	//WebViewTextureRender
	class WebViewTextureRender : public WebView
	{

		Q_OBJECT

	public:
		WebViewTextureRender(const QString &tex_name, QSize size);
		virtual ~WebViewTextureRender();

	public:
		const QString &texture_name() const;
		void render();

	protected: //overriden from WebView
		bool event(QEvent *event);
		void paintEvent(QPaintEvent *event);

	private slots:
		void repaintRequested(const QRect& dirtyRect);
		void scrollRequested(int dx, int dy, const QRect& scrollRect);

	private:
		void _draw();

	private:
		OgreTextureRender *_texture;
		QRegion _dirty_region;
		WebViewTextureRenderThread *_thread;

		friend class WebViewTextureRenderThread;
	};

}

#endif //CYMO_WEB_VIEW_TEXTURE_RENDER_H