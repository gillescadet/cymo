//Gilles Cadet (August 2009)

#ifndef STREAM_SELECTOR_H
#define STREAM_SELECTOR_H

#include <QWidget>

namespace CYMO
{
	class DataStream;
}

class Ui_StreamSelector;

class StreamSelector : public QWidget
{
	
	Q_OBJECT

public:
	StreamSelector();
	virtual ~StreamSelector();
	
public slots:
	void on_fileRadio_clicked(bool checked);
	void on_fileButton_clicked(bool checked);
	void on_handleRadio_clicked(bool checked);
	void on_chooseButton_clicked(bool checked);
	void on_refreshButton_clicked(bool checked);

public:
	void refresh();
	void select(bool audio);

signals:
	void _stream_selected(CYMO::DataStream *stream, bool audio);

private:
	Ui_StreamSelector *ui;
	bool _audio;
};

#endif //STREAM_SELECTOR_H