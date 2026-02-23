//Gilles Cadet (November 2009)

#ifndef CYMO_PROPERTY_H
#define CYMO_PROPERTY_H

#include "cymo_core.h"

#include <QByteArray>
#include <QDataStream>
#include <QVector>

namespace CYMO
{

	class PropertyBase;

	//PropertyBag
	class CYMO_CORE_API PropertyBag
	{
	public:
		PropertyBag();

	public:
		void reset();
		void touch();
		bool updated() const;	

	public:
		QByteArray to_updated_data();
		void from_updated_data(QByteArray &data);

	protected:
		void add(PropertyBase &property);

	private:
		void _reset(unsigned char property_index);
		void _touch(unsigned char property_index);
		bool _updated(unsigned char property_index) const;

	private:
		QVector<PropertyBase *> _properties;
		int _updates;

		friend class PropertyBase;
	};

	//PropertyBase
	class CYMO_CORE_API PropertyBase
	{
	public:
		PropertyBase();
		~PropertyBase();

	public:		
		void reset();
		void touch();
		bool updated() const;

	protected:
		virtual void write_to_stream(QDataStream &ds) = 0;
		virtual void read_from_stream(QDataStream &ds) = 0;

	private:
		PropertyBag *_bag;
		unsigned char _index;

		friend class PropertyBag;
	};

	//Property
	template <typename TYPE>
	class Property : public PropertyBase
	{
	public:
		Property()
		{
		}

	public:
		const TYPE &get() const
		{
			return _value;
		}
		void set(const TYPE &value)
		{
			if (_value != value) {
				_value = value;
				touch();
			}
		}

	private:
		void write_to_stream(QDataStream &ds)
		{
			ds << _value;
		}
		void read_from_stream(QDataStream &ds)
		{
			TYPE v;
			ds >> v;
			set(v);
		}

	private:
		TYPE _value;
	};

}

#endif //CYMO_PROPERTY_H