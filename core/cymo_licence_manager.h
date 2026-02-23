#include <QByteArray>

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QByteArray>
#include <QDate>
#include <QVector>

namespace CYMO
{

	//LicenceManager
	class CYMO_CORE_API LicenceManager : public Singleton<LicenceManager>
	{
	private:
		LicenceManager();
		virtual ~LicenceManager();

	public:	
		void decode_key(QString key);
		QByteArray encode_key(QDate last_day, int mode, QString owner) const;
		bool has_expired() const;				
		bool is_bad_owner(QString owner) const;
		bool is_valid() const;
		bool is_well_formed() const;
		QByteArray get_key() const;		
		QDate get_last_day() const;
		//QVector<QString> get_mac_addresses() const;
		int get_mode() const;
		QString get_owner() const;
		void print();

	private:		
		void _initialise();

	private:
		QByteArray _key;
		bool _has_expired;
		QDate _first_day;
		QDate _last_day;
		QDate _today;
		bool _is_well_formed;
		int _mode;
		QString _owner;

		friend class Singleton<LicenceManager>;
	};

}