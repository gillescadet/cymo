//Gilles Cadet (August 2009)

#ifndef IMAGE_WIDGET_H
#define IMAGE_WIDGET_H

#include <QStringList>
#include <QWidget>

class ImageWidget2 : public QWidget
{
public:
	ImageWidget2(QWidget *parent);

public:
	void paintEvent(QPaintEvent *event);
	void update_image(const QImage &image, const QStringList &text);

private:
	QImage _image;
	QStringList _text;
};

#endif //IMAGE_WIDGET_H