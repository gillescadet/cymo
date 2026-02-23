#include "test_client.h"
#include <QtGui/QApplication>

test_client *w;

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
	w = new test_client();
	qInstallMsgHandler(qtMessageHandler);
	w->show();
	return a.exec();
}
