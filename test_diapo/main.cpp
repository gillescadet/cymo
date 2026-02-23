//Gilles Cadet (December 2009)

#include "test_diapo.h"
#include "test_client.h"
#include <QtGui/QApplication>

test_diapo *w;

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
	w = new test_diapo;
	qInstallMsgHandler(qtMessageHandler);
	w->show();
	(new test_client)->show();
	return a.exec();
}
