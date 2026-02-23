#include "xyz2bmp.h"

#include <stdio.h>
#include <float.h>
#include <math.h>

#include <QFileDialog>

xyz2bmp::xyz2bmp(QWidget *parent, Qt::WFlags flags)
: QMainWindow(parent, flags)
{
	ui.setupUi(this);
	connect(ui.actionOpen, SIGNAL(triggered()), this, SLOT(_on_open_file()));
}

xyz2bmp::~xyz2bmp()
{

}

static void _heat_color(float x, unsigned char *c)
{
	float cf[3] = {0.0f, 0.0f, 0.0f};
	if (x < 0.25f) {
		cf[1] = 4.0f * x;
		cf[2] = 1.0f;
	}
	else if (x < 0.5f) {
		cf[1] = 1.0f;
		cf[2] = 2.0f - 4.0f * x;
	}
	else if (x < 0.75f) {
		cf[0] = 4.0f * x - 2.0f;
		cf[1] = 1.0f;
	}
	else {
		cf[0] = 1.0f;
		cf[1] = 4.0f - 4.0f * x;
	}
	c[0] = cf[0] * 255;
	c[1] = cf[1] * 255;
	c[2] = cf[2] * 255;
}

void xyz2bmp::_on_open_file()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("Open XYZ file"), "d://models//mnt", tr("XYZ Files (*.xyz)"));
	if (!fileName.isEmpty()) {
		FILE *f = fopen(fileName.toAscii(), "rb");		
		if (f) {
			double p_min[3] = {FLT_MAX, FLT_MAX, FLT_MAX}, p_max[3] = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
			int p_count = 0;
			char str[256];
			while (fgets(str, 256,  f)) {
				float p[3];
				if (sscanf(str, "%f %f %f", &p[0], &p[1], &p[2]) == 3) {
					for (int i = 0; i < 3; i++) {
						p_min[i] = __min(p_min[i], p[i]);
						p_max[i] = __max(p_max[i], p[i]);
					}
					p_count++;
				}
			}						
			log("p_min [" + qNum(p_min[0]) + ", " + qNum(p_min[1]) + ", " + qNum(p_min[2]) + "]");
			log("p_max [" + qNum(p_max[0]) + ", " + qNum(p_max[1]) + ", " + qNum(p_max[2]) + "]");
			double w = p_max[0] - p_min[0];
			double h = p_max[1] - p_min[1];
			double z = p_max[2] - p_min[2];
			double rx = sqrt((1 - h / w) * (1 - h / w) + 4 * h * p_count / w);
			double x = ((h / w - 1) + rx) / (2 * h / w);
			double y = p_count / x;
			log("points : " + qNum(p_count));
			log("res : " + qNum(x) + "x" + qNum(y) + " => " + qNum(x*y));
			log("step : " + qNum(w/(x-1)) + ", " + qNum(h/(y-1)));
			int step = w/(x-1);
			QSize size(x, y);
			QImage image(size, QImage::Format_RGB32);
			float *vertices = new float[3 * p_count], *v;
			fseek(f, 0, SEEK_SET);
			while (fgets(str, 256,  f)) {
				float p[3];
				if (sscanf(str, "%f %f %f", &p[0], &p[1], &p[2]) == 3) {					
					int i = (p[0] - p_min[0]) / step;
					int j = y - 1 - (p[1] - p_min[1]) / step;
					int k = (p[2] - p_min[2]) / z * 255;
					unsigned char *rgb = image.scanLine(j) + i * 4;
					//_heat_color(1.0 - ((p[2] - p_min[2]) / z), rgb);
					rgb[0] = k;
					rgb[1] = k;
					rgb[2] = k;	
					//3E
					v = vertices + (int)((j * x + i) * 3);
					v[0] = (p[0] - p_min[0]) * 0.001f;
					v[1] = (p[1] - p_min[1]) * 0.001f;
					v[2] = p[2] * 0.001f;
				}
			}
			ui.widget->image = image;
			image.save("d://test.tif");			
			fclose(f);
			FILE *fout = fopen("d://models/raw/test.raw", "wt");
			if (fout) {				
				for (int j = 0; j < y-1; j++) {
					for (int i = 0; i < x-1; i++) {
						v = vertices + (int)((j * x + i) * 3);
						fprintf(fout, "%f %f %f ", v[0], v[1], v[2]);
						v += 3;
						fprintf(fout, "%f %f %f ", v[0], v[1], v[2]);
						v += (int)(3 * x);
						fprintf(fout, "%f %f %f ", v[0], v[1], v[2]);
						v -= 3;
						fprintf(fout, "%f %f %f\n", v[0], v[1], v[2]);
					}
				}
				fclose(fout);
			}
			delete [] vertices;
			update();
		}
	}
}

void xyz2bmp::log(const QString log_message)
{
	ui.textEdit->append(log_message);
}
