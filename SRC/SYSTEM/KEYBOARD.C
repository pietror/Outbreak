/////////////////////////////////////////////////
//                                             //
//   KEYBOARD.C                                //
//   (c)1994 by PietroArts                     //
//   Keyboard INT Handler                      //
//                                             //
/////////////////////////////////////////////////

#include	"tb.h"


void	(__interrupt __far *prev_int_09)();

char KeyboardMap[128];

char KbdQueue[KBDQUEUESIZE];
UINT KbdQueueTail = 0;
UINT KbdQueueHead = 0;
UINT KbdQueueOverflow = FALSE;

int	KbdDriverActive=FALSE;
int ImmediateQuit=FALSE;
char cdecl Int9SubHandler();


/*
FUNCTION:	KeyboardInt
SYNOPSIS:
RETURNS:	-
CODED:      02/11/94 15:15
BY:			Pietro Mokrosh
HISTORY:	-
DESCRIPT:	Hooked to Int 09 Irq1 Keyboard Data Ready
-----------------------------------------------------------------------------*/

//void __interrupt __far KeyboardInt()
void __interrupt KeyboardInt()
{
	char LastKey;

	LastKey=Int9SubHandler();					//fetch the key

	if(LastKey == 0x54)							//SysReq
		ImmediateQuit = TRUE;
		//Error(errEnd,EMARK, "Operator Request");

	KbdQueue[KbdQueueTail] = LastKey;

	if(++KbdQueueTail > KBDQUEUESIZE)
		KbdQueueTail = 0;
	if(KbdQueueTail == KbdQueueHead)
		KbdQueueOverflow = TRUE;


	if(LastKey<0x80)							//key pressed
			KeyboardMap[LastKey]=1;
	else										//key released
			KeyboardMap[LastKey-0x80]=0;

	if(LastKey==0x54)							//alt sysreq
		ImmediateQuit=TRUE;

	//_chain_intr( prev_int_09 );	   //don't chain old int! it sucks!
}

/*
FUNCTION:	InstallKeyboard
SYNOPSIS:
RETURNS:	-
CODED:		02/11/94 15:18
BY:			Pietro Mokrosh
HISTORY:	-
DESCRIPT:	Takes Keyboard INT09 to own handler
-----------------------------------------------------------------------------*/
void InstallKeyboard()
{
	if(KbdDriverActive!=TRUE)
	{
		memset(KeyboardMap,0,128);						//Set No Keys Pressed

		prev_int_09 = _dos_getvect( 0x09 );
		_dos_setvect( 0x09, KeyboardInt );

		KbdDriverActive=TRUE;
	}
}

/*
FUNCTION:	RemoveKeyboard
SYNOPSIS:
RETURNS:	-
CODED:		02/11/94 15:18
BY:			Pietro Mokrosh
HISTORY:	-
DESCRIPT:	Hooked to Int 09 Irq1 Keyboard Data Ready
-----------------------------------------------------------------------------*/
void RemoveKeyboard()
{
	if(KbdDriverActive==TRUE)
	{
		_dos_setvect( 0x1c, prev_int_09 );
		KbdDriverActive=FALSE;
	}
}


