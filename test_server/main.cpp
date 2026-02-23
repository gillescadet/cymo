//Gilles Cadet (October 2009)

#include "test_server.h"
#include <QtGui/QApplication>

test_server *w;

void qtMessageHandler(QtMsgType type, const char* msg)
{	
	switch (type)
	{
	case QtDebugMsg: w->log("[QtDebug]: " + QString::fromAscii(msg)); break;
	case QtWarningMsg: w->log("[QtWarning]: " + QString::fromAscii(msg)); break;
	case QtCriticalMsg: w->log("[QtCritical]: " + QString::fromAscii(msg)); break;
	case QtFatalMsg: w->log("[QtFatal]" + QString::fromAscii(msg)); break;
	}
}

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	w = new test_server();
	qInstallMsgHandler(qtMessageHandler);
	w->show();
	return a.exec();
}
