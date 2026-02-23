//Gilles Cadet (January 2010)

#include "image_widget2.h"

#include <QPainter>

//ImageWidget2

ImageWidget2::ImageWidget2(QWidget *parent) : QWidget(parent)
{
}

void ImageWidget2::paintEvent(QPaintEvent *event)
{
	QPainter painter(this);
	painter.drawImage(QPoint(), _image);
	painter.setPen(Qt::red);
	for (int i = 0; i < _text.size(); i++)
		painter.drawText(8, 16 + i * 16, _text[i]);
}

void ImageWidget2::update_image(const QImage &image, const QStringList &text)
{		
	_image = image.copy();		
	_text = text;
	repaint();
}
