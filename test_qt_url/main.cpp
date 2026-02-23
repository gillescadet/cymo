#include "test_qt_url.h"
#include <QtGui/QApplication>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	test_qt_url w;
	w.show();
	return a.exec();
}
