//Gilles Cadet (November 2009)

#ifndef CYMO_VOICE_TALK_ID_H
#define CYMO_VOICE_TALK_ID_H

#include "cymo_core.h"

namespace CYMO
{

	//VoiceTalkID
	class VoiceTalkID
	{
	public:	
		static const int UNDEFINED = 0xFFFF;
		static const int MAX_TALK_ID = 1 << (16 - NetHandleID::PEER_ID_BIT_COUNT);
		static const int TALK_ID_MASK = MAX_TALK_ID - 1;

	public:
		VoiceTalkID() { _id = UNDEFINED; }
		VoiceTalkID(int peer_id, int talk_id) 
		{ 
			_id = (peer_id & NetHandleID::PEER_ID_MASK) | ((index & MAX_TALK_ID) << NetHandleID::PEER_ID_BIT_COUNT);
		}
		~VoiceTalkID() {}

	public:
		operator unsigned short() const { return _id; }
		operator unsigned short &() { return _id; }

	public:
		bool is_defined() const { return _id == UNDEFINED; }
		int peer_id() const { return _id & NetHandleID::PEER_ID_MASK; }		
		int talk_id() const { return (_id >> NetHandleID::PEER_ID_BIT_COUNT) & TALK_ID_MASK; }

	private:
		unsigned short _id;
	};

}

#endif //CYMO_VOICE_TALK_ID_H