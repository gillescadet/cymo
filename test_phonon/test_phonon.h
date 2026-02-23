#ifndef TEST_PHONON_H
#define TEST_PHONON_H

#include <QtGui/QMainWindow>
#include "ui_test_phonon.h"

class test_phonon : public QMainWindow
{
	Q_OBJECT

public:
	test_phonon(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_phonon();

private slots:
	void _on_open_file();

private:
	Ui::test_phononClass ui;
};

#endif // TEST_PHONON_H
