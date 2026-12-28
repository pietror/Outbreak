/////////////////////////////////////////////////
//                                             //
//   TIMER.CPP                                 //
//   (c)1995 by PietroArts                     //
//   Timer Handler                             //
//                                             //
/////////////////////////////////////////////////

#include "tb.h"

// 									_TIMER.ASM - file scope access only!
extern "C"
{
	void 	cdecl _TimerOn(void);
	void 	cdecl _TimerOff(void);
	UINT  	cdecl _TimerCount(void);
	//UINT  	cdecl _TimerLap(void);	//bug!
}


TimerDriver timerdrv;

TimerDriver::TimerDriver()
{
	//printf("Loading Timer Driver\n");
	offset=hioffset=0;
	_TimerOn();
}

TimerDriver::~TimerDriver()
{
	_TimerOff();
}

UINT TimerDriver::get()
{
	int tmp;
	_TimerOff();
	if((tmp =_TimerCount()) == -1)			//resolution overflow
		{offset = 0;hioffset++;}
	else
		if ( (offset+=tmp) > 0xffffffff)	//offset overflow
			{offset=0; hioffset++;}
	_TimerOn();
	return(offset);
}

//


UINT Timer::Start()
{
	running = TRUE;
	started = timerdrv.get();
	return(0);
}

UINT Timer::Stop()
{
	if(running)
	{
		running = FALSE;
		stopped = timerdrv.get();
	}
	return(stopped-started);
}

UINT Timer::Reset()
{
	running = FALSE;
	started = timerdrv.get();
	stopped = started;
	return(0);
}


UINT Timer::Get()
{
	if (running)
		return(timerdrv.get() - started);
	else
		return (stopped-started);
}

