//Gilles Cadet (August 2009)

#ifndef IMAGE_WIDGET_H
#define IMAGE_WIDGET_H

#include <QWidget>
#include <QPainter>

class ImageWidget : public QWidget
{
public:
	ImageWidget(QWidget *parent) : QWidget(parent)
	{
	}

public:
	void paintEvent(QPaintEvent *event)
	{
		QPainter painter(this);
		painter.drawImage(QPoint(), image);
	}

public:
	QImage image;
};

#endif //IMAGE_WIDGET_H