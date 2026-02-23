//Gilles Cadet (November 2009)

#ifndef CYMO_CODEC_H
#define CYMO_CODEC_H

#include "cymo_core.h"

#include "cymo_key_value_list.h"

#include <QtDebug>
#include <QString>

namespace CYMO
{

	class KeyValueList;

	//Codec
	class CYMO_CORE_API Codec
	{
	public:
		const QString &name() const { return _name; }

	public:
		virtual const KeyValueList &get_properties() const
		{
			return _properties;
		}
		virtual QString get_property(const QString &property) const
		{
			qWarning() << "[Codec::get_property] Not supported property: " + property;
			return QString();
		}
		virtual bool set_properties(const KeyValueList &keys)
		{
			qWarning() << "[Codec::set_properties] Not supported";
			return false;
		}
		virtual bool set_property(const QString &property, const QString &value)
		{
			qWarning() << "[Codec::set_property] Not supported property: " + property;
			return false;
		}

	protected:
		Codec(QString name) : _name(name) {}
		virtual ~Codec() {}

	protected:
		KeyValueList _properties;

	private:
		virtual bool _initialise(const KeyValueList &keys) = 0;

	private:
		const QString _name;	

		friend class CodecManager;
	};

}

#endif //CYMO_CODEC_H