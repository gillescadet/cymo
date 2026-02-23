//Gilles Cadet (December 2009)

#include "cymo_debug.h"

#include "ui_cymo_debug.h"

#ifdef CYMO_DEBUG

using namespace CYMO;

template <>
Debug *Singleton<Debug>::_instance = NULL;

//Debug

Debug::Debug() :
_ui(new Ui_Debug)
{
	_ui->setupUi(this);
	connect(this, SIGNAL(_add_trace(const QString &)), SLOT(_on_add_trace(const QString &)));
}

Debug::~Debug()
{
	delete _ui;
}

void Debug::clear()
{
	_ui->textEdit->clear();
}

void Debug::trace(const QString &text)
{
	emit _add_trace(text);
}

void Debug::_on_add_trace(const QString &text)
{
	_ui->textEdit->append(text);
	if (!isVisible())
		show();
}

#endif