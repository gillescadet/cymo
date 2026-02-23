//Gilles Cadet (August 2009)

#include "cymo_web_plugin_factory.h"

#include <QUrl>
#include <QtDebug>

using namespace CYMO;

WebPluginFactory::WebPluginFactory(QObject *parent) : QWebPluginFactory(parent)
{
}

WebPluginFactory::~WebPluginFactory()
{
}

QObject * WebPluginFactory::create(const QString & mimeType, 
								   const QUrl & url, 
								   const QStringList & argumentNames, 
								   const QStringList & argumentValues ) const
{
	qDebug() << "Plugin Factory mimeType: " + mimeType;
	qDebug() << "Plugin Factory url: " + url.toString();
	for (int i = 0; i < argumentNames.size() && i < argumentValues.size(); i++)
		qDebug() << "Plugin Factory argument: " + argumentNames[i] + "= " + argumentValues[i];
	return 0;
}

QList<QWebPluginFactory::Plugin> WebPluginFactory::plugins() const
{
	QList<QWebPluginFactory::Plugin> empty_list;
	return empty_list;
}