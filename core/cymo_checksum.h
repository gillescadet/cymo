//Gilles Cadet (November 2009)

#ifndef CYMO_CHECKSUM_H
#define CYMO_CHECKSUM_H

#include <QString>

namespace CYMO
{

	struct Checksum256Data;
	
	//Checksum
	class Checksum
	{
	public:
		Checksum();

	public:
		virtual QByteArray get() = 0;
		virtual void update(const unsigned char *data, int size) = 0;
		
	};

	//Checksum256
	class Checksum256 : public Checksum
	{
	public:
		Checksum256();
		virtual ~Checksum256();

	public:
		QByteArray get();
		void update(const unsigned char *data, int size);

	private:
		Checksum256Data *_d;

	};

}

#endif