
#include <QtCore/QCoreApplication>

#include <QImage>

#include "math.h"

float frac(float x)
{
	return fabs(x - (int)x);
}

int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);

	for (int effect = 1; effect <= 4; effect++) {
		QImage image(QSize(512, 512), QImage::Format_ARGB32);
		for (int y = 0; y < 512; y++) {
			unsigned char *p = image.scanLine(y);
			for (int x = 0; x < 512; x++) {
				const float rx =  2.0f * x / 511 - 1;
				const float ry =  2.0f * y / 511 - 1;
				const float bar = pow(2 * abs(frac((rx + ry) * effect) - 0.5), 2.2);
				int ibar = bar * 255;
				if (ibar < 0)
					ibar = 0;
				if (ibar > 255)
					ibar = 255;
				p[0] = ibar;
				p[1] = ibar;
				p[2] = ibar;
				p[3] = ibar;
				p += 4;
			}
		}	
		QString file_name = "fake_reflection" + QString::number(effect) + ".png";
		image.save(file_name);
		printf("Done %d\n", effect);
	}

	return a.exec();
}
