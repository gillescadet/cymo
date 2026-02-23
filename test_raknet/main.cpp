#include "test_raknet.h"
#include <QtGui/QApplication>
#include <QInputDialog>

test_raknet *w = NULL;

void qtMessageHandler(QtMsgType type, const char* msg)
{	
	switch (type)
	{
	case QtDebugMsg: w->log("[QtDebug]: " + QString::fromAscii(msg)); break;
	case QtWarningMsg: w->log("[QtWarning]: " + QString::fromAscii(msg)); break;
	case QtCriticalMsg: w->log("[QtCritical]: " + QString::fromAscii(msg)); break;
	case QtFatalMsg:
		w->log("QtFatal" + QString::fromAscii(msg));
		abort();
	}
}

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	w = new test_raknet;
	qInstallMsgHandler(qtMessageHandler);
	w->initialise(QInputDialog().getInt(w, "Message", "Is Server?", 1, 0, 1));
	w->show();
	return a.exec();
}
