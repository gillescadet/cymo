#include "test_theora.h"
#include "../test_client/test_client.h"
#include <QtGui/QApplication>

test_theora *w = NULL;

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
	w = new test_theora;	
	qInstallMsgHandler(qtMessageHandler);
	w->show();	
	//(new test_theora)->show();
	//(new test_theora)->show();
	//(new test_theora)->show();
	(new test_client)->show();
	return a.exec();
}