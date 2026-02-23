//Gilles Cadet (August 2009)

#ifndef CYMO_NET_OBJECT_H
#define CYMO_NET_OBJECT_H

#include "cymo_core.h"

#include <QString>

namespace CYMO
{

	class NetClass;
	class NetHandle;

	//NetObject
	class CYMO_CORE_API NetObject
	{

	public:
		const QString &name() const { return _name; }
		const QString &short_name() const { return _short_name; }

	protected:
		NetObject(const QString &name);
		virtual ~NetObject();

	public:
		NetClass *get_class();
		NetHandle *get_main_handle();
		const QString &get_name() const;

	protected:
		virtual void on_attach(NetHandle *nh) {}
		virtual void on_detach(NetHandle *nh) {}
		virtual int on_error(int error_code, const QByteArray &error_str);

	private:
		void attach(NetHandle *nh);
		void detach(NetHandle *nh);

	private:
		NetClass *_nc;
		NetHandle *_main_handle;
		QString _name;
		QString _short_name;
		int _ref_count;

		friend class NetClass;
		friend class NetHandle;
	};

}

#endif //CYMO_NET_OBJECT_H