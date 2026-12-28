
#include "tb.h"

int	VideoPage;
UINT	TotalPageFlips;

UINT	fps, rfps;			//fps are relative, rfps are physical!
Timer 	VsyncClock, TotalTime;
UINT	VsyncPeriod;
UINT	VsyncPeriodZone;

extern MouseDriver 	mouse;


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* PageFlip                                                                  */
/*                                                                           */
/* Flips Visible/Hidden Pages, restarts VsyncClock and computes FPS.         */
/*---------------------------------------------------------------------------*/
void PageFlip()
{
	VideoPage=~VideoPage;						//Visual Page!
	TotalPageFlips++;
	fps = 1000000 / (VsyncClock.Get()+1);			// us in sec / us for one frame
	setActivePage(VideoPage?0:1);
	setVisualPage(VideoPage?1:0);
	rfps = 1000000 / (VsyncClock.Get()+1);			// us in sec / us for one frame
	VsyncClock.Start();
}



//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* InitVsyncClock()                                                          */
/*                                                                           */
/* Initializes Vsync Event System.                                           */
/*---------------------------------------------------------------------------*/
void InitVsyncClock()
{
	TotalTime.Start();

	VsyncClock.Start();
	VsyncClock.Get();
	VsyncClock.Stop();		//reset clock

	WaitForVsyncEnd();
	VsyncClock.Start();
	WaitForVsyncStart();
	VsyncPeriod = VsyncClock.Get();
	VsyncClock.Start();
	VsyncPeriodZone = VsyncPeriod - ((VsyncPeriod/100)*5);	//95% !!

}

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* GetVsyncEvent()                                                           */
/*                                                                           */
/* If there is any Vsync Event queued (virtually - no real queue is mainta-  */
/* ined as yet. It just measures time between Now and last PageFlip.)        */
/* it gets it to our class Event and returns TRUE, else _SET_ Event to       */
/* evNothing and returns FALSE.                                              */
/*---------------------------------------------------------------------------*/

BOOL Event::GetVsyncEvent()
{
	UINT now = VsyncClock.Get();
	if (now < VsyncPeriodZone)
	{
		what = evNothing;
		return FALSE;
	}
	if (now > VsyncPeriodZone && now < VsyncPeriod)
	{
		what = evVsync;
		vsync.skipped = 0;
		return TRUE;
	}
	what = evVsync;
	vsync.skipped = (now / VsyncPeriod) + 1;
	return TRUE;
}




//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* GetMouseEvent()                                                           */
/*                                                                           */
/* If there is any Mouse Event queued, it gets it and return TRUE.           */
/*---------------------------------------------------------------------------*/
BOOL Event::GetMouseEvent()
{
	int	x,y;

	if(::mouse.ButtonGoneDown())
	{
		what=evMouseDown;
		::mouse.GetPos(x, y);
		mouse.where.x=x;
		mouse.where.y=y;
		//Prof->mark("evMouseDown ", mouse.where );
		return TRUE;
	}

	if(::mouse.ButtonGoneUp())
	{
		what=evMouseUp;
		::mouse.GetPos(x, y);
		mouse.where.x=x;
		mouse.where.y=y;
		//Prof->mark("evMouseUp ", mouse.where);
		return TRUE;
	}

	::mouse.GetChange(x, y);
	if(x!=0 || y!=0)
	{
		::mouse.GetPos(x, y);
		what=evMouseMove;
		mouse.where.x=x;
		mouse.where.y=y;
		//Prof->mark("evMouseMove ", mouse.where );
		return TRUE;
	}
	what = evNothing;
	return FALSE;
}


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* GetKeyEvent()                                                             */
/*                                                                           */
/* If there is any keyevent available in KbdQueue (updated by INT9 Keyboard  */
/* Handler) it gets it and return TRUE.                                      */
/*---------------------------------------------------------------------------*/
BOOL Event::GetKeyEvent()
{
	if(KbdQueueHead!=KbdQueueTail)				//queue not empty
	{
		char newkey = KbdQueue[KbdQueueHead];
		if(++KbdQueueHead > KBDQUEUESIZE)
			KbdQueueHead=0;

		if(newkey < 0x80)		//key pressed
		{
			what = evKeyDown;
			key.keyCode = newkey;
			return TRUE;
		}
		else
		{
			what = evKeyUp;
			key.keyCode = newkey - 0x80;
			return TRUE;
		}
	}
	what = evNothing;
	return FALSE;
}

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 18-MAY-95 09:24 */
/* GetPlayerCtrlEvent()                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
BOOL Event::GetPlayerCtrlEvent()
{
	if (KeyboardMap[keyCtrl]==0)	//NO Ctrl keycodes --------------------
	{
		if (KeyboardMap[keyLeft] == 1 ||
			KeyboardMap[keyRight]== 1 ||
			KeyboardMap[keyUp]   == 1 ||
			KeyboardMap[keyDown] == 1 ||
			KeyboardMap[keyW] == 1 ||
			KeyboardMap[keySpace]== 1   )
		{
			what = evCommand;
			message.command = cmNpcCtrl;
			message.infoInt = 0;

			if(KeyboardMap[keyLeft] == 1)
				message.infoInt |= objcmdLeft;

			if(KeyboardMap[keyRight] == 1)
				message.infoInt |= objcmdRight;

			if(KeyboardMap[keyUp] == 1)
				message.infoInt |= objcmdForward;

			if(KeyboardMap[keyDown] == 1)
				message.infoInt |= objcmdBackward;

			if(KeyboardMap[keyW] == 1)
				message.infoInt |= objcmdDrawWpn;

			if(KeyboardMap[keySpace] == 1)
				message.infoInt |= objcmdShot;

			return TRUE;
		}
	}
	return FALSE;
}
