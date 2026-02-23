#include "test_qt_url.h"

#include <QUrl>

test_qt_url::test_qt_url(QWidget *parent, Qt::WFlags flags)
	: QMainWindow(parent, flags)
{
	ui.setupUi(this);
}

test_qt_url::~test_qt_url()
{

}

void test_qt_url::on_pushButton_clicked()
{
	QUrl url(ui.lineEdit->text());
	ui.textEdit->append("scheme: " + url.scheme());
	ui.textEdit->append("user name: " + url.userName());
	ui.textEdit->append("password: " + url.password());
	ui.textEdit->append("host: " + url.host());	
	ui.textEdit->append("port: " + QString::number(url.port()));
	ui.textEdit->append("path: " + url.path());
	ui.textEdit->append("fragment: " + url.fragment());
	for (int i = 0; i < url.queryItems().size(); i++)
		ui.textEdit->append("query " + url.queryItems().at(i).first + ": " + url.queryItems().at(i).second);
}