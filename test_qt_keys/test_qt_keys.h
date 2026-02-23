#ifndef TEST_QT_KEYS_H
#define TEST_QT_KEYS_H

#include <QtGui/QMainWindow>
#include "ui_test_qt_keys.h"

#include <QHash>
#include <QString>

class test_qt_keys : public QMainWindow
{
	Q_OBJECT

public:
	test_qt_keys(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_qt_keys();

protected:
	void keyPressEvent(QKeyEvent *key_event);

private:
	Ui::test_qt_keysClass ui;
	QHash<int, QString> _key_names;
};

#endif // TEST_QT_KEYS_H
