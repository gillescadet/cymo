#ifndef XYZ2BMP_H
#define XYZ2BMP_H

#include <QtGui/QMainWindow>
#include "ui_xyz2bmp.h"

class xyz2bmp : public QMainWindow
{
	Q_OBJECT

public:
	xyz2bmp(QWidget *parent = 0, Qt::WFlags flags = 0);
	~xyz2bmp();

public:
	void log(const QString log_message);

private slots:
	void _on_open_file();

private:
	Ui::xyz2bmpClass ui;
};

#endif // XYZ2BMP_H
