#include "test_qt_keys.h"
#include <QtGui/QApplication>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	test_qt_keys w;
	w.show();
	return a.exec();
}
