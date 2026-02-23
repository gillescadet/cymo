//Gilles Cadet (May 2010)

#include "cymo_licence_manager.h"

#include "cymo_version.h"

#include <QCoreApplication>
#include <QFile>
#include <QSettings>
#include <QtDebug>
#include <QtEndian>
//#include <QHostInfo>
//#include <QNetworkInterface>
#include <QtDebug>

using namespace CYMO;

//LicenceManager

template<>
LicenceManager *Singleton<LicenceManager>::_instance = NULL;

LicenceManager::LicenceManager() :
_first_day(2007, 2, 7),
_last_day(2007, 2, 7),
_today(QDate::currentDate()),
_mode(0),
_is_well_formed(false),
_has_expired(true)
{	
	_initialise();
}

LicenceManager::~LicenceManager()
{
}

static int _hexa_to_int(char val)
{
	if (val >= '0' && val <= '9')
		return val - '0';
	if (val >= 'a' && val <= 'f')
		return 10 + val - 'a';
	if (val >= 'A' && val <= 'F')
		return 10 + val - 'A';
	Q_ASSERT_X(false, "_hexa_to_int", "invalid hex char");
	return -1;
}

static char _int_to_hexa(int val)
{
	if (val < 10)
		return '0' + val;
	return 'A' + val - 10;
}

void LicenceManager::decode_key(QString a_key)
{	
	QByteArray clean_key;
	for (int i = 0; i < a_key.size(); i++) {
		if (a_key[i].isDigit() || (a_key[i] >= 'a' && a_key[i] <= 'f') ||  (a_key[i] >= 'A' && a_key[i] <= 'F')) {
			clean_key.append(a_key[i].toUpper().toAscii());
			if (clean_key.size() == 4 || clean_key.size() == 9 || clean_key.size() == 14)
				clean_key.append('-');
		}
	}
	_is_well_formed = false;
	_last_day = _first_day;
	_has_expired = true;
	_mode = 0;
	_owner.clear();
	_key = clean_key;
	if (_key.size() != 19)
		return;
	for (int i = 0; i < 9; i++) {		
		if (_key[i] != '-') {
			const int val = _hexa_to_int(_key[i]) + (_hexa_to_int(_key[i+1]) << 4);
			_owner.append(QChar(val));
			i++;
		}
	}
	quint32 code = 0;
	for (int i = 10, j = 0; i < 19; i++) {
		if (_key[i] != '-') {
			bool ok;
			code |= _hexa_to_int(_key[i]) << (4 * j);
			j++;
		}
	}
	const quint16 read_cheksum = code & 0xFFFF;
	code >>= 16; 
	const quint16 computed_checksum = qChecksum((const char *)&code, 4) ^ qChecksum(_owner.toAscii().data(), 4);	
	_last_day = _first_day.addDays(code >> 3);
	_mode = code & 0x7;
	_is_well_formed = computed_checksum == read_cheksum;
#if 0
	QString host_name = QHostInfo::localHostName().toUpper();
	if (host_name.size() > 4)
		host_name.resize(4);
	_bad_owner = _owner.indexOf(host_name) != 0;
#else
	//_bad_owner = false;
#endif
	_has_expired = QDate::currentDate().daysTo(_last_day) < 0;
}

QByteArray LicenceManager::encode_key(QDate last_day, int mode, QString owner) const
{
	const int d = _first_day.daysTo(last_day);
	if (d < 0)
		return "0000-0000-0000-0000";	
	QByteArray new_key;
	owner = owner.toUpper();
	for (int i = 0 ; i < 4; i++) {		
		if (i >= owner.size())
			owner.append('X');
		const int val = owner[i].toAscii();
		new_key.append(_int_to_hexa(val & 0xF));
		new_key.append(_int_to_hexa((val>>4) & 0xF));
		if (i == 1 || i == 3)
			new_key.append('-');
	}
	quint32 code = ((d & 0x1FFF) << 3) | (mode & 0x7);	
	code = (code << 16) | (qChecksum((const char *)&code, 4) ^ qChecksum(owner.toAscii().data(), 4));
	for (int i = 0 ; i < 8; i++, code >>= 4) {
		new_key.append(_int_to_hexa(code & 0xF));
		if (i == 3)
			new_key.append('-');
	}
	return new_key;
}

bool LicenceManager::has_expired() const
{
	return _has_expired;
}

bool LicenceManager::is_well_formed() const
{
	return _is_well_formed;
}

int LicenceManager::get_mode() const
{
	return _mode;
}

QByteArray LicenceManager::get_key() const
{
	return _key;
}

QDate LicenceManager::get_last_day() const
{
	return _last_day;
}

void LicenceManager::_initialise()
{
	QCoreApplication::setOrganizationName("EyeDBox");
    QCoreApplication::setOrganizationDomain("eyedbox.com");
    QCoreApplication::setApplicationName(CYMO_PRODUCT);
	QSettings date_settings;
	QDate last_date = date_settings.value("last_date", _today).toDate();
	if (last_date.daysTo(_today) < -1) { //one day tolerance
		qDebug() << "[LicenceManager::_initialise] Warning! System date has changed";
		_today = last_date;
	}
	else
		date_settings.setValue("last_date", _today);
	QSettings conf_settings(QCoreApplication::applicationDirPath() + "/cymo.ini", QSettings::IniFormat);
	QString key = conf_settings.value("main/key").toString();
	//try to open FILE
	QString key_file = QCoreApplication::applicationDirPath() + '/' + key;
	if (QFile::exists(key_file)) { //read 19 first cars
		QFile file(key_file);
		if (file.open(QIODevice::ReadOnly | QFile::Text))
			key = file.read(19);
	}
	decode_key(key.toAscii());
}

void LicenceManager::print()
{
	if (is_valid())
		qDebug() << CYMO_PRODUCT" licence is valid:";
	else
		qWarning() << CYMO_PRODUCT" licence is NOT valid:";
	qDebug() << " - key: " + QString(_key.data());
	qDebug() << " - mode: " + qNum(_mode);
	qDebug() << " - expiration: " + _last_day.toString();
	qDebug() << " - owner: " + _owner;
	qDebug() << " - well formed: " + QString(_is_well_formed ? "yes" : "no");
	//qDebug() << " - bad owner: " + QString(_bad_owner ? "yes" : "no");
	qDebug() << " - expired: " + QString(_has_expired ? "yes" : "no");	
}

QString LicenceManager::get_owner() const
{
	return _owner;
}

bool LicenceManager::is_bad_owner(QString owner) const
{
	owner = owner.toUpper();
	if (owner.size() > 4)
		owner.resize(4);
	return _owner.indexOf(owner) != 0;
}

bool LicenceManager::is_valid() const
{
	return _is_well_formed /*&& !_bad_owner*/ && !_has_expired;
}