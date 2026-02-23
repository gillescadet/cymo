//Gilles Cadet (November 2009)

#include "cymo_system.h"

#include "GetTime.h"

#include <QDateTime>
#include <QTime>

using namespace CYMO;

template<>
System *Singleton<System>::_instance = NULL;

System::System()
{
	_start_time = current_time();	
	QTime time = QDateTime::currentDateTime().time();
	_midnight_time = (((time.hour()) * 60 + time.minute()) * 60 + time.second()) * 1000 + time.msec();
	_midnight_time -= _start_time;
	_midnight_offset = 0;
}

System::~System()
{
}

Time64 System::current_time() const
{
	return RakNet::GetTimeMS();
}

Time64 System::chrono_us() const
{
	return RakNet::GetTimeUS();
}

int System::elapsed_time() const
{
	return current_time() - _start_time;
}

int System::elapsed_time_since_midnight() const
{
	return current_time() + _midnight_time + _midnight_offset;
}

void System::set_midnight_time(int midnight_time)
{
	_midnight_offset = midnight_time - (current_time() + _midnight_time);
}

Time64 System::start_time() const
{
	return _start_time;
}

#if defined(Q_OS_WIN)

#include <conio.h>

int System::kbhit(void)
{
	return ::kbhit();
}

int System::getch(void)
{
	return ::getch();
}

#else

#include <sys/time.h> /* struct timeval, select() */
/* ICANON, ECHO, TCSANOW, struct termios */
#include <termios.h> /* tcgetattr(), tcsetattr() */
#include <stdlib.h> /* atexit(), exit() */
#include <unistd.h> /* read() */
#include <stdio.h> /* printf() */
#include <string.h> /* memcpy */

static struct termios g_old_kbd_mode;
/*****************************************************************************
*****************************************************************************/
static void cooked(void)
{
	tcsetattr(0, TCSANOW, &g_old_kbd_mode);
}
/*****************************************************************************
*****************************************************************************/
static void raw(void)
{
	static char init;
/**/
	struct termios new_kbd_mode;

	if(init)
		return;
/* put keyboard (stdin, actually) in raw, unbuffered mode */
	tcgetattr(0, &g_old_kbd_mode);
	memcpy(&new_kbd_mode, &g_old_kbd_mode, sizeof(struct termios));
	new_kbd_mode.c_lflag &= ~(ICANON | ECHO);
	new_kbd_mode.c_cc[VTIME] = 0;
	new_kbd_mode.c_cc[VMIN] = 1;
	tcsetattr(0, TCSANOW, &new_kbd_mode);
/* when we exit, go back to normal, "cooked" mode */
	atexit(cooked);

	init = 1;
}
/*****************************************************************************
*****************************************************************************/
int System::kbhit(void)
{
	struct timeval timeout;
	fd_set read_handles;
	int status;

	raw();
/* check stdin (fd 0) for activity */
	FD_ZERO(&read_handles);
	FD_SET(0, &read_handles);
	timeout.tv_sec = timeout.tv_usec = 0;
	status = select(0 + 1, &read_handles, NULL, NULL, &timeout);
	if(status < 0)
	{
		printf("select() failed in kbhit()\n");
		exit(1);
	}
	return status;
}
/*****************************************************************************
*****************************************************************************/
int System::getch(void)
{
	unsigned char temp;

	raw();
/* stdin = fd 0 */
	if(read(0, &temp, 1) != 1)
		return 0;
	return temp;
}

#endif