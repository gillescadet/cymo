//Gilles Cadet (November 2009)

#ifndef CYMO_VOICE_MANAGER_H
#define CYMO_VOICE_MANAGER_H

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QVector>

namespace CYMO
{

	class VoiceCoder;
	class VoiceDecoder;

	//VoiceManager
	class CYMO_CORE_API VoiceManager : public Singleton<VoiceManager>
	{
	public:
		VoiceCoder *create_voice_coder();
		VoiceDecoder *create_voice_decoder();
		void destroy_voice_coder(VoiceCoder *coder);
		void destroy_voice_decoder(VoiceDecoder *decoder);

	private:
		VoiceManager();
		virtual ~VoiceManager();

	private:
		QVector<VoiceCoder *> _voice_coders;
		QVector<VoiceDecoder *> _voice_decoders;

		friend class Singleton<VoiceManager>;
	};

}

#endif //CYMO_VOICE_MANAGER_H