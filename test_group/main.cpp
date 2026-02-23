#include "test_group.h"
#include "test_client.h"
#include <QtGui/QApplication>

test_group *w;

void qtMessageHandler(QtMsgType type, const char* msg)
{	
	switch (type)
	{
	case QtDebugMsg: w->external_log("[QtDebug]: " + QString::fromAscii(msg)); break;
	case QtWarningMsg: w->external_log("[QtWarning]: " + QString::fromAscii(msg)); break;
	case QtCriticalMsg: w->external_log("[QtCritical]: " + QString::fromAscii(msg)); break;
	case QtFatalMsg:
		w->external_log("QtFatal" + QString::fromAscii(msg));
		abort();
	}
}

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	w = new test_group;
	qInstallMsgHandler(qtMessageHandler);
	w->show();
	test_client *c = new test_client;
	c->connect(c, SIGNAL(on_net_event(void *)), w, SLOT(on_net_event(void *)));
	c->show();
	return a.exec();
}