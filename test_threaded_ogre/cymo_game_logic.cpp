//Gilles Cadet (December 2009)

#include "cymo_game_logic.h"

#include <QCloseEvent>
#include <QCoreApplication>
#include <QEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QMoveEvent>
#include <QResizeEvent>
#include <QWheelEvent>
#include <QtDebug>

using namespace CYMO;

GameLogic::GameLogic()
{
	_prepare_keyboard();
}

GameLogic::~GameLogic()
{
}

bool GameLogic::event(QEvent *event)
{
	switch(event->type()) {
		case QEvent::Close:
			close_event(static_cast<QCloseEvent *>(event));
			break;
		case QEvent::FocusIn:
		case QEvent::FocusOut:
			focus_event(static_cast<QFocusEvent *>(event));
			break;
		case QEvent::KeyPress:
			if (static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape)
				QCoreApplication::quit();
		case QEvent::KeyRelease:
			key_event(static_cast<QKeyEvent *>(event));
			break;
		case QEvent::MouseButtonDblClick:
		case QEvent::MouseMove:
		case QEvent::MouseButtonPress:
		case QEvent::MouseButtonRelease:
			//mouse_event(static_cast<QMouseEvent *>(event));
			break;
		case QEvent::Move:
			move_event(static_cast<QMoveEvent *>(event));
			break;		
		case QEvent::Resize:
			resize_event(static_cast<QResizeEvent *>(event));
			break;		
		case QEvent::Wheel:
			wheel_event(static_cast<QWheelEvent *>(event));
		default:
			return QObject::event(event);
	}
	return true;
}

QString GameLogic::_modifiers_to_string(Qt::KeyboardModifiers modifiers)
{
	QString m;
	if (modifiers & Qt::ShiftModifier) m += "S";
	if (modifiers & Qt::ControlModifier) m += "C";
	if (modifiers & Qt::AltModifier) m += "A";
	if (modifiers & Qt::MetaModifier) m += "M";
	if (modifiers & Qt::KeypadModifier) m += "K";
	if (modifiers & Qt::GroupSwitchModifier) m += "G";
	if (!m.isEmpty())
		m = "[" + m + "]";
	return m;
}

void GameLogic::close_event(QCloseEvent *close_event)
{
	qDebug() << "Close";
}

void GameLogic::focus_event(QFocusEvent *focus_event)
{
	QString type = "Unknown";
	if (focus_event->type() == QEvent::FocusIn)
		type = "In";
	else if (focus_event->type() == QEvent::FocusOut)
		type = "Out";
	qDebug() << "Focus " + type;
}

void GameLogic::key_event(QKeyEvent *key_event)
{
	QString type = "Unknown";
	if (key_event->type() == QEvent::KeyPress)
		type = "Press";
	else if (key_event->type() == QEvent::KeyRelease)
		type = "Release";
	QString m = _modifiers_to_string(key_event->modifiers());
	qDebug() << "Key " + type + " " + _key_names.value(key_event->key(), "UNKNOWN") + ": " + key_event->text() + " (" + QString().number(key_event->count()) + ") " + m;
}

void GameLogic::mouse_event(QMouseEvent *mouse_event)
{
	QString type = "Unknown";
	if (mouse_event->type() == QEvent::MouseButtonDblClick)
		type = "DblClick";
	else if (mouse_event->type() == QEvent::MouseButtonPress)
		type = "Press";
	else if (mouse_event->type() == QEvent::MouseButtonRelease)
		type = "Release";
	else if (mouse_event->type() == QEvent::MouseMove)
		type = "Move";
	QString button = "?";
	if (mouse_event->button() == Qt::LeftButton)
		button = "L";
	else if (mouse_event->button() == Qt::MidButton)
		button = "M";
	else if (mouse_event->button() == Qt::RightButton)
		button = "R";
	QString buttons = "";
	if (mouse_event->buttons() & Qt::LeftButton)
		buttons += "L";
	if (mouse_event->buttons() & Qt::MidButton)
		buttons += "M";
	if (mouse_event->buttons() & Qt::RightButton)
		buttons += "R";
	if (!buttons.isEmpty())
		buttons = "[" + buttons + "]";
	QString m = _modifiers_to_string(mouse_event->modifiers());
	qDebug() << "Mouse " + type + " " + button + " " + buttons + " @ (" + QString().number(mouse_event->pos().x()) + ", " + QString().number(mouse_event->pos().y()) + ")";
}

void GameLogic::move_event(QMoveEvent *move_event)
{
	qDebug() << "Move from (" + QString().number(move_event->oldPos().x()) + ", " + QString().number(move_event->oldPos().y()) + ") to " + 
		"(" + QString().number(move_event->pos().x()) + ", " + QString().number(move_event->pos().y()) + ")";
}

void GameLogic::resize_event(QResizeEvent *resize_event)
{
	qDebug() << "Resize from (" + QString().number(resize_event->oldSize().width()) + ", " + QString().number(resize_event->oldSize().height()) + ") to " + 
		"(" + QString().number(resize_event->size().width()) + ", " + QString().number(resize_event->size().height()) + ")";
}

void GameLogic::wheel_event(QWheelEvent *wheel_event)
{
	QString buttons = "";
	if (wheel_event->buttons() & Qt::LeftButton)
		buttons += "L";
	if (wheel_event->buttons() & Qt::MidButton)
		buttons += "M";
	if (wheel_event->buttons() & Qt::RightButton)
		buttons += "R";
	if (!buttons.isEmpty())
		buttons = "[" + buttons + "]";
	QString m = _modifiers_to_string(wheel_event->modifiers());
	qDebug() << "Wheel " + QString().number(wheel_event->delta()) + " " + buttons + " @ (" + QString().number(wheel_event->pos().x()) + ", " + QString().number(wheel_event->pos().y()) + ")";
}

void GameLogic::_prepare_keyboard()
{
	_key_names.insert(0x01000000, "Qt::Key_Escape");
	_key_names.insert(0x01000001, "Qt::Key_Tab");
	_key_names.insert(0x01000002, "Qt::Key_Backtab");
	_key_names.insert(0x01000003, "Qt::Key_Backspace");
	_key_names.insert(0x01000004, "Qt::Key_Return");
	_key_names.insert(0x01000005, "Qt::Key_Enter");
	_key_names.insert(0x01000006, "Qt::Key_Insert");
	_key_names.insert(0x01000007, "Qt::Key_Delete");
	_key_names.insert(0x01000008, "Qt::Key_Pause");
	_key_names.insert(0x01000009, "Qt::Key_Print");
	_key_names.insert(0x0100000a, "Qt::Key_SysReq");
	_key_names.insert(0x0100000b, "Qt::Key_Clear");
	_key_names.insert(0x01000010, "Qt::Key_Home");
	_key_names.insert(0x01000011, "Qt::Key_End");
	_key_names.insert(0x01000012, "Qt::Key_Left");
	_key_names.insert(0x01000013, "Qt::Key_Up");
	_key_names.insert(0x01000014, "Qt::Key_Right");
	_key_names.insert(0x01000015, "Qt::Key_Down");
	_key_names.insert(0x01000016, "Qt::Key_PageUp");
	_key_names.insert(0x01000017, "Qt::Key_PageDown");
	_key_names.insert(0x01000020, "Qt::Key_Shift");
	_key_names.insert(0x01000021, "Qt::Key_Control");
	_key_names.insert(0x01000022, "Qt::Key_Meta");
	_key_names.insert(0x01000023, "Qt::Key_Alt");
	_key_names.insert(0x01001103, "Qt::Key_AltGr");
	_key_names.insert(0x01000024, "Qt::Key_CapsLock");
	_key_names.insert(0x01000025, "Qt::Key_NumLock");
	_key_names.insert(0x01000026, "Qt::Key_ScrollLock");
	_key_names.insert(0x01000030, "Qt::Key_F1");
	_key_names.insert(0x01000031, "Qt::Key_F2");
	_key_names.insert(0x01000032, "Qt::Key_F3");
	_key_names.insert(0x01000033, "Qt::Key_F4");
	_key_names.insert(0x01000034, "Qt::Key_F5");
	_key_names.insert(0x01000035, "Qt::Key_F6");
	_key_names.insert(0x01000036, "Qt::Key_F7");
	_key_names.insert(0x01000037, "Qt::Key_F8");
	_key_names.insert(0x01000038, "Qt::Key_F9");
	_key_names.insert(0x01000039, "Qt::Key_F10");
	_key_names.insert(0x0100003a, "Qt::Key_F11");
	_key_names.insert(0x0100003b, "Qt::Key_F12");
	_key_names.insert(0x0100003c, "Qt::Key_F13");
	_key_names.insert(0x0100003d, "Qt::Key_F14");
	_key_names.insert(0x0100003e, "Qt::Key_F15");
	_key_names.insert(0x0100003f, "Qt::Key_F16");
	_key_names.insert(0x01000040, "Qt::Key_F17");
	_key_names.insert(0x01000041, "Qt::Key_F18");
	_key_names.insert(0x01000042, "Qt::Key_F19");
	_key_names.insert(0x01000043, "Qt::Key_F20");
	_key_names.insert(0x01000044, "Qt::Key_F21");
	_key_names.insert(0x01000045, "Qt::Key_F22");
	_key_names.insert(0x01000046, "Qt::Key_F23");
	_key_names.insert(0x01000047, "Qt::Key_F24");
	_key_names.insert(0x01000048, "Qt::Key_F25");
	_key_names.insert(0x01000049, "Qt::Key_F26");
	_key_names.insert(0x0100004a, "Qt::Key_F27");
	_key_names.insert(0x0100004b, "Qt::Key_F28");
	_key_names.insert(0x0100004c, "Qt::Key_F29");
	_key_names.insert(0x0100004d, "Qt::Key_F30");
	_key_names.insert(0x0100004e, "Qt::Key_F31");
	_key_names.insert(0x0100004f, "Qt::Key_F32");
	_key_names.insert(0x01000050, "Qt::Key_F33");
	_key_names.insert(0x01000051, "Qt::Key_F34");
	_key_names.insert(0x01000052, "Qt::Key_F35");
	_key_names.insert(0x01000053, "Qt::Key_Super_L");
	_key_names.insert(0x01000054, "Qt::Key_Super_R");
	_key_names.insert(0x01000055, "Qt::Key_Menu");
	_key_names.insert(0x01000056, "Qt::Key_Hyper_L");
	_key_names.insert(0x01000057, "Qt::Key_Hyper_R");
	_key_names.insert(0x01000058, "Qt::Key_Help");
	_key_names.insert(0x01000059, "Qt::Key_Direction_L");
	_key_names.insert(0x01000060, "Qt::Key_Direction_R");
	_key_names.insert(0x20, "Qt::Key_Space");
	_key_names.insert(0x20, "Qt::Key_Any");
	_key_names.insert(0x21, "Qt::Key_Exclam");
	_key_names.insert(0x22, "Qt::Key_QuoteDbl");
	_key_names.insert(0x23, "Qt::Key_NumberSign");
	_key_names.insert(0x24, "Qt::Key_Dollar");
	_key_names.insert(0x25, "Qt::Key_Percent");
	_key_names.insert(0x26, "Qt::Key_Ampersand");
	_key_names.insert(0x27, "Qt::Key_Apostrophe");
	_key_names.insert(0x28, "Qt::Key_ParenLeft");
	_key_names.insert(0x29, "Qt::Key_ParenRight");
	_key_names.insert(0x2a, "Qt::Key_Asterisk");
	_key_names.insert(0x2b, "Qt::Key_Plus");
	_key_names.insert(0x2c, "Qt::Key_Comma");
	_key_names.insert(0x2d, "Qt::Key_Minus");
	_key_names.insert(0x2e, "Qt::Key_Period");
	_key_names.insert(0x2f, "Qt::Key_Slash");
	_key_names.insert(0x30, "Qt::Key_0");
	_key_names.insert(0x31, "Qt::Key_1");
	_key_names.insert(0x32, "Qt::Key_2");
	_key_names.insert(0x33, "Qt::Key_3");
	_key_names.insert(0x34, "Qt::Key_4");
	_key_names.insert(0x35, "Qt::Key_5");
	_key_names.insert(0x36, "Qt::Key_6");
	_key_names.insert(0x37, "Qt::Key_7");
	_key_names.insert(0x38, "Qt::Key_8");
	_key_names.insert(0x39, "Qt::Key_9");
	_key_names.insert(0x3a, "Qt::Key_Colon");
	_key_names.insert(0x3b, "Qt::Key_Semicolon");
	_key_names.insert(0x3c, "Qt::Key_Less");
	_key_names.insert(0x3d, "Qt::Key_Equal");
	_key_names.insert(0x3e, "Qt::Key_Greater");
	_key_names.insert(0x3f, "Qt::Key_Question");
	_key_names.insert(0x40, "Qt::Key_At");
	_key_names.insert(0x41, "Qt::Key_A");
	_key_names.insert(0x42, "Qt::Key_B");
	_key_names.insert(0x43, "Qt::Key_C");
	_key_names.insert(0x44, "Qt::Key_D");
	_key_names.insert(0x45, "Qt::Key_E");
	_key_names.insert(0x46, "Qt::Key_F");
	_key_names.insert(0x47, "Qt::Key_G");
	_key_names.insert(0x48, "Qt::Key_H");
	_key_names.insert(0x49, "Qt::Key_I");
	_key_names.insert(0x4a, "Qt::Key_J");
	_key_names.insert(0x4b, "Qt::Key_K");
	_key_names.insert(0x4c, "Qt::Key_L");
	_key_names.insert(0x4d, "Qt::Key_M");
	_key_names.insert(0x4e, "Qt::Key_N");
	_key_names.insert(0x4f, "Qt::Key_O");
	_key_names.insert(0x50, "Qt::Key_P");
	_key_names.insert(0x51, "Qt::Key_Q");
	_key_names.insert(0x52, "Qt::Key_R");
	_key_names.insert(0x53, "Qt::Key_S");
	_key_names.insert(0x54, "Qt::Key_T");
	_key_names.insert(0x55, "Qt::Key_U");
	_key_names.insert(0x56, "Qt::Key_V");
	_key_names.insert(0x57, "Qt::Key_W");
	_key_names.insert(0x58, "Qt::Key_X");
	_key_names.insert(0x59, "Qt::Key_Y");
	_key_names.insert(0x5a, "Qt::Key_Z");
	_key_names.insert(0x5b, "Qt::Key_BracketLeft");
	_key_names.insert(0x5c, "Qt::Key_Backslash");
	_key_names.insert(0x5d, "Qt::Key_BracketRight");
	_key_names.insert(0x5e, "Qt::Key_AsciiCircum");
	_key_names.insert(0x5f, "Qt::Key_Underscore");
	_key_names.insert(0x60, "Qt::Key_QuoteLeft");
	_key_names.insert(0x7b, "Qt::Key_BraceLeft");
	_key_names.insert(0x7c, "Qt::Key_Bar");
	_key_names.insert(0x7d, "Qt::Key_BraceRight");
	_key_names.insert(0x7e, "Qt::Key_AsciiTilde");
	_key_names.insert(0x0a0, "Qt::Key_nobreakspace");
	_key_names.insert(0x0a1, "Qt::Key_exclamdown");
	_key_names.insert(0x0a2, "Qt::Key_cent");
	_key_names.insert(0x0a3, "Qt::Key_sterling");
	_key_names.insert(0x0a4, "Qt::Key_currency");
	_key_names.insert(0x0a5, "Qt::Key_yen");
	_key_names.insert(0x0a6, "Qt::Key_brokenbar");
	_key_names.insert(0x0a7, "Qt::Key_section");
	_key_names.insert(0x0a8, "Qt::Key_diaeresis");
	_key_names.insert(0x0a9, "Qt::Key_copyright");
	_key_names.insert(0x0aa, "Qt::Key_ordfeminine");
	_key_names.insert(0x0ab, "Qt::Key_guillemotleft");
	_key_names.insert(0x0ac, "Qt::Key_notsign");
	_key_names.insert(0x0ad, "Qt::Key_hyphen");
	_key_names.insert(0x0ae, "Qt::Key_registered");
	_key_names.insert(0x0af, "Qt::Key_macron");
	_key_names.insert(0x0b0, "Qt::Key_degree");
	_key_names.insert(0x0b1, "Qt::Key_plusminus");
	_key_names.insert(0x0b2, "Qt::Key_twosuperior");
	_key_names.insert(0x0b3, "Qt::Key_threesuperior");
	_key_names.insert(0x0b4, "Qt::Key_acute");
	_key_names.insert(0x0b5, "Qt::Key_mu");
	_key_names.insert(0x0b6, "Qt::Key_paragraph");
	_key_names.insert(0x0b7, "Qt::Key_periodcentered");
	_key_names.insert(0x0b8, "Qt::Key_cedilla");
	_key_names.insert(0x0b9, "Qt::Key_onesuperior");
	_key_names.insert(0x0ba, "Qt::Key_masculine");
	_key_names.insert(0x0bb, "Qt::Key_guillemotright");
	_key_names.insert(0x0bc, "Qt::Key_onequarter");
	_key_names.insert(0x0bd, "Qt::Key_onehalf");
	_key_names.insert(0x0be, "Qt::Key_threequarters");
	_key_names.insert(0x0bf, "Qt::Key_questiondown");
	_key_names.insert(0x0c0, "Qt::Key_Agrave");
	_key_names.insert(0x0c1, "Qt::Key_Aacute");
	_key_names.insert(0x0c2, "Qt::Key_Acircumflex");
	_key_names.insert(0x0c3, "Qt::Key_Atilde");
	_key_names.insert(0x0c4, "Qt::Key_Adiaeresis");
	_key_names.insert(0x0c5, "Qt::Key_Aring");
	_key_names.insert(0x0c6, "Qt::Key_AE");
	_key_names.insert(0x0c7, "Qt::Key_Ccedilla");
	_key_names.insert(0x0c8, "Qt::Key_Egrave");
	_key_names.insert(0x0c9, "Qt::Key_Eacute");
	_key_names.insert(0x0ca, "Qt::Key_Ecircumflex");
	_key_names.insert(0x0cb, "Qt::Key_Ediaeresis");
	_key_names.insert(0x0cc, "Qt::Key_Igrave");
	_key_names.insert(0x0cd, "Qt::Key_Iacute");
	_key_names.insert(0x0ce, "Qt::Key_Icircumflex");
	_key_names.insert(0x0cf, "Qt::Key_Idiaeresis");
	_key_names.insert(0x0d0, "Qt::Key_ETH");
	_key_names.insert(0x0d1, "Qt::Key_Ntilde");
	_key_names.insert(0x0d2, "Qt::Key_Ograve");
	_key_names.insert(0x0d3, "Qt::Key_Oacute");
	_key_names.insert(0x0d4, "Qt::Key_Ocircumflex");
	_key_names.insert(0x0d5, "Qt::Key_Otilde");
	_key_names.insert(0x0d6, "Qt::Key_Odiaeresis");
	_key_names.insert(0x0d7, "Qt::Key_multiply");
	_key_names.insert(0x0d8, "Qt::Key_Ooblique");
	_key_names.insert(0x0d9, "Qt::Key_Ugrave");
	_key_names.insert(0x0da, "Qt::Key_Uacute");
	_key_names.insert(0x0db, "Qt::Key_Ucircumflex");
	_key_names.insert(0x0dc, "Qt::Key_Udiaeresis");
	_key_names.insert(0x0dd, "Qt::Key_Yacute");
	_key_names.insert(0x0de, "Qt::Key_THORN");
	_key_names.insert(0x0df, "Qt::Key_ssharp");
	_key_names.insert(0x0f7, "Qt::Key_division");
	_key_names.insert(0x0ff, "Qt::Key_ydiaeresis");
	_key_names.insert(0x01001120, "Qt::Key_Multi_key");
	_key_names.insert(0x01001137, "Qt::Key_Codeinput");
	_key_names.insert(0x0100113c, "Qt::Key_SingleCandidate");
	_key_names.insert(0x0100113d, "Qt::Key_MultipleCandidate");
	_key_names.insert(0x0100113e, "Qt::Key_PreviousCandidate");
	_key_names.insert(0x0100117e, "Qt::Key_Mode_switch");
	_key_names.insert(0x01001121, "Qt::Key_Kanji");
	_key_names.insert(0x01001122, "Qt::Key_Muhenkan");
	_key_names.insert(0x01001123, "Qt::Key_Henkan");
	_key_names.insert(0x01001124, "Qt::Key_Romaji");
	_key_names.insert(0x01001125, "Qt::Key_Hiragana");
	_key_names.insert(0x01001126, "Qt::Key_Katakana");
	_key_names.insert(0x01001127, "Qt::Key_Hiragana_Katakana");
	_key_names.insert(0x01001128, "Qt::Key_Zenkaku");
	_key_names.insert(0x01001129, "Qt::Key_Hankaku");
	_key_names.insert(0x0100112a, "Qt::Key_Zenkaku_Hankaku");
	_key_names.insert(0x0100112b, "Qt::Key_Touroku");
	_key_names.insert(0x0100112c, "Qt::Key_Massyo");
	_key_names.insert(0x0100112d, "Qt::Key_Kana_Lock");
	_key_names.insert(0x0100112e, "Qt::Key_Kana_Shift");
	_key_names.insert(0x0100112f, "Qt::Key_Eisu_Shift");
	_key_names.insert(0x01001130, "Qt::Key_Eisu_toggle");
	_key_names.insert(0x01001131, "Qt::Key_Hangul");
	_key_names.insert(0x01001132, "Qt::Key_Hangul_Start");
	_key_names.insert(0x01001133, "Qt::Key_Hangul_End");
	_key_names.insert(0x01001134, "Qt::Key_Hangul_Hanja");
	_key_names.insert(0x01001135, "Qt::Key_Hangul_Jamo");
	_key_names.insert(0x01001136, "Qt::Key_Hangul_Romaja");
	_key_names.insert(0x01001138, "Qt::Key_Hangul_Jeonja");
	_key_names.insert(0x01001139, "Qt::Key_Hangul_Banja");
	_key_names.insert(0x0100113a, "Qt::Key_Hangul_PreHanja");
	_key_names.insert(0x0100113b, "Qt::Key_Hangul_PostHanja");
	_key_names.insert(0x0100113f, "Qt::Key_Hangul_Special");
	_key_names.insert(0x01001250, "Qt::Key_Dead_Grave");
	_key_names.insert(0x01001251, "Qt::Key_Dead_Acute");
	_key_names.insert(0x01001252, "Qt::Key_Dead_Circumflex");
	_key_names.insert(0x01001253, "Qt::Key_Dead_Tilde");
	_key_names.insert(0x01001254, "Qt::Key_Dead_Macron");
	_key_names.insert(0x01001255, "Qt::Key_Dead_Breve");
	_key_names.insert(0x01001256, "Qt::Key_Dead_Abovedot");
	_key_names.insert(0x01001257, "Qt::Key_Dead_Diaeresis");
	_key_names.insert(0x01001258, "Qt::Key_Dead_Abovering");
	_key_names.insert(0x01001259, "Qt::Key_Dead_Doubleacute");
	_key_names.insert(0x0100125a, "Qt::Key_Dead_Caron");
	_key_names.insert(0x0100125b, "Qt::Key_Dead_Cedilla");
	_key_names.insert(0x0100125c, "Qt::Key_Dead_Ogonek");
	_key_names.insert(0x0100125d, "Qt::Key_Dead_Iota");
	_key_names.insert(0x0100125e, "Qt::Key_Dead_Voiced_Sound");
	_key_names.insert(0x0100125f, "Qt::Key_Dead_Semivoiced_Sound");
	_key_names.insert(0x01001260, "Qt::Key_Dead_Belowdot");
	_key_names.insert(0x01001261, "Qt::Key_Dead_Hook");
	_key_names.insert(0x01001262, "Qt::Key_Dead_Horn");
	_key_names.insert(0x01000061, "Qt::Key_Back");
	_key_names.insert(0x01000062, "Qt::Key_Forward");
	_key_names.insert(0x01000063, "Qt::Key_Stop");
	_key_names.insert(0x01000064, "Qt::Key_Refresh");
	_key_names.insert(0x01000070, "Qt::Key_VolumeDown");
	_key_names.insert(0x01000071, "Qt::Key_VolumeMute");
	_key_names.insert(0x01000072, "Qt::Key_VolumeUp");
	_key_names.insert(0x01000073, "Qt::Key_BassBoost");
	_key_names.insert(0x01000074, "Qt::Key_BassUp");
	_key_names.insert(0x01000075, "Qt::Key_BassDown");
	_key_names.insert(0x01000076, "Qt::Key_TrebleUp");
	_key_names.insert(0x01000077, "Qt::Key_TrebleDown");
	_key_names.insert(0x01000080, "Qt::Key_MediaPlay");
	_key_names.insert(0x01000081, "Qt::Key_MediaStop");
	_key_names.insert(0x01000082, "Qt::Key_MediaPrevious");
	_key_names.insert(0x01000083, "Qt::Key_MediaNext");
	_key_names.insert(0x01000084, "Qt::Key_MediaRecord");
	_key_names.insert(0x01000090, "Qt::Key_HomePage");
	_key_names.insert(0x01000091, "Qt::Key_Favorites");
	_key_names.insert(0x01000092, "Qt::Key_Search");
	_key_names.insert(0x01000093, "Qt::Key_Standby");
	_key_names.insert(0x01000094, "Qt::Key_OpenUrl");
	_key_names.insert(0x010000a0, "Qt::Key_LaunchMail");
	_key_names.insert(0x010000a1, "Qt::Key_LaunchMedia");
	_key_names.insert(0x010000a2, "Qt::Key_Launch0");
	_key_names.insert(0x010000a3, "Qt::Key_Launch1");
	_key_names.insert(0x010000a4, "Qt::Key_Launch2");
	_key_names.insert(0x010000a5, "Qt::Key_Launch3");
	_key_names.insert(0x010000a6, "Qt::Key_Launch4");
	_key_names.insert(0x010000a7, "Qt::Key_Launch5");
	_key_names.insert(0x010000a8, "Qt::Key_Launch6");
	_key_names.insert(0x010000a9, "Qt::Key_Launch7");
	_key_names.insert(0x010000aa, "Qt::Key_Launch8");
	_key_names.insert(0x010000ab, "Qt::Key_Launch9");
	_key_names.insert(0x010000ac, "Qt::Key_LaunchA");
	_key_names.insert(0x010000ad, "Qt::Key_LaunchB");
	_key_names.insert(0x010000ae, "Qt::Key_LaunchC");
	_key_names.insert(0x010000af, "Qt::Key_LaunchD");
	_key_names.insert(0x010000b0, "Qt::Key_LaunchE");
	_key_names.insert(0x010000b1, "Qt::Key_LaunchF");
	_key_names.insert(0x0100ffff, "Qt::Key_MediaLast");
	_key_names.insert(0x01ffffff, "Qt::Key_unknown");
	_key_names.insert(0x01100004, "Qt::Key_Call");
	_key_names.insert(0x01100000, "Qt::Key_Context1");
	_key_names.insert(0x01100001, "Qt::Key_Context2");
	_key_names.insert(0x01100002, "Qt::Key_Context3");
	_key_names.insert(0x01100003, "Qt::Key_Context4");
	_key_names.insert(0x01100006, "Qt::Key_Flip");
	_key_names.insert(0x01100005, "Qt::Key_Hangup");
	_key_names.insert(0x01010002, "Qt::Key_No");
	_key_names.insert(0x01010000, "Qt::Key_Select");
	_key_names.insert(0x01010001, "Qt::Key_Yes");
	_key_names.insert(0x01020003, "Qt::Key_Execute");
	_key_names.insert(0x01020002, "Qt::Key_Printer");
	_key_names.insert(0x01020005, "Qt::Key_Play");
	_key_names.insert(0x01020004, "Qt::Key_Sleep");
	_key_names.insert(0x01020006, "Qt::Key_Zoom");
	_key_names.insert(0x01020001, "Qt::Key_Cancel");
}