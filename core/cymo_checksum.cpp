//Gilles Cadet (November 2009)

#include "cymo_checksum.h"

#include <QtGlobal>

#include "sha2/sha2.h"

#if BYTE_ORDER == LITTLE_ENDIAN
#	if Q_BYTE_ORDER == Q_BIG_ENDIAN
#		error sha2 BYTE_ORDER must be defined with BIG_ENDIAN
#	endif
#else
#	if Q_BYTE_ORDER == Q_LITTLE_ENDIAN
#		error sha2 BYTE_ORDER must be defined with LITTLE_ENDIAN
#	endif
#endif

//Checksum256Data

namespace CYMO
{

	struct Checksum256Data
	{
		SHA256_CTX ctx256;
	};

}

using namespace CYMO;

Checksum::Checksum()
{
	Q_ASSERT_X(sizeof(u_int8_t) == 1, "Checksum::Checksum", "sizeof(u_int8_t)");
	Q_ASSERT_X(sizeof(u_int32_t) == 4, "Checksum::Checksum", "sizeof(u_int32_t)");
	Q_ASSERT_X(sizeof(u_int64_t) == 8, "Checksum::Checksum", "sizeof(u_int64_t)");
}
	
//Checksum256

Checksum256::Checksum256() : _d(new Checksum256Data)
{
	SHA256_Init(&_d->ctx256);
}

Checksum256::~Checksum256()
{
	delete _d;
}

QByteArray Checksum256::get()
{
	char str[SHA256_DIGEST_STRING_LENGTH];
	SHA256_End(&_d->ctx256, str);
	return QByteArray(str);
}

void Checksum256::update(const unsigned char *data, int size)
{
	SHA256_Update(&_d->ctx256, data, size);
}
