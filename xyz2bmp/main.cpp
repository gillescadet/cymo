#include "xyz2bmp.h"
#include <QtGui/QApplication>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	xyz2bmp w;
	w.show();
	return a.exec();
}
