//Gilles Cadet (September 2009)

#ifndef CYMO_NET_SIGNATURE_FACTORY_H
#define CYMO_NET_SIGNATURE_FACTORY_H

namespace CYMO
{

	//NetSignatureFactory
	class NetSignatureFactory : Singleton<NetSignatureFactory>
	{
	public:
		NetSignatureFactory();
		virtual ~NetSignatureFactory();

	private:
		void get_signatureid(int class_id, const QByteArray &sig);

	};

}

#endif //CYMO_NET_SIGNATURE_FACTORY_H