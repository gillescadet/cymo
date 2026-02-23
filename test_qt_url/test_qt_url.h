#ifndef TEST_QT_URL_H
#define TEST_QT_URL_H

#include <QtGui/QMainWindow>
#include "ui_test_qt_url.h"

class test_qt_url : public QMainWindow
{
	Q_OBJECT

public:
	test_qt_url(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_qt_url();

public slots:
	void on_pushButton_clicked();

private:
	Ui::test_qt_urlClass ui;
};

#endif // TEST_QT_URL_H
