#include "test_phonon.h"
#include <QtGui/QApplication>

int main(int argc, char *argv[])
{
	qRegisterMetaType<size_t>();
	QApplication a(argc, argv);
	test_phonon w;
	w.show();
	return a.exec();
}
