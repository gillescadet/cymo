//Gilles Cadet (November 2009)

#ifndef CYMO_SYSTEM_H
#define CYMO_SYSTEM_H

#include "cymo_core.h"

#include "cymo_singleton.h"
#include "cymo_time64.h"

namespace CYMO
{	

	//System
	class CYMO_CORE_API System : public Singleton<System>
	{	
	public:		
		inline Time64 chrono_us() const;
		Time64 current_time() const;
		int elapsed_time() const; //since start
		int elapsed_time_since_midnight() const;
		int getch();
		int kbhit();	
		void set_midnight_time(int midnight_time);
		Time64 start_time() const;

	private:
		System();
		virtual ~System();

	private:
		Time64 _start_time;
		Time64 _midnight_time;
		int _midnight_offset;

		friend class Singleton<System>;
	};

}

#endif //CYMO_SYSTEM_H