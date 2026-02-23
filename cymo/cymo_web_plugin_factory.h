//Gilles Cadet (August 2009)

#ifndef CYMO_WEB_PLUGIN_FACTORY_H
#define CYMO_WEB_PLUGIN_FACTORY_H

#include "cymo_precompiler.h"

#include <QWebPluginFactory>

namespace CYMO
{
	//class WebPluginFactory
	class WebPluginFactory : public QWebPluginFactory
	{
	public:
		WebPluginFactory(QObject *parent);
		virtual ~WebPluginFactory();

	public: //override QWebPluginFactory
		QObject * create( 
			const QString & mimeType, 
			const QUrl & url, 
			const QStringList & argumentNames, 
			const QStringList & argumentValues ) const;
		virtual QList<Plugin> plugins() const;
	};

}

#endif //CYMO_WEB_PLUGIN_FACTORY_H