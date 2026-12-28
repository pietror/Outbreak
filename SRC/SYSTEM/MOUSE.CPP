/////////////////////////////////////////////////
//                                             //
//   MOUSE.CPP                                 //
//   (c)1995 by PietroArts                     //
//   Mouse Driver                              //
//                                             //
/////////////////////////////////////////////////


#include "tb.h"

//One global instance of driver in system!
MouseDriver mouse;
static LastXpos = 0, LastYpos = 0;

extern "C"
{
	extern int MouseInstalled;
	extern int MouseXMotion;
	extern int MouseYMotion;
	extern int MouseButton;

	int cdecl _MouseInit(void);
	int cdecl _ReadMouse(void);
}



/*---------------------------------------------------------------------------*/
/*                                                   Created: 16-APR-95 13:45*/
/* Constructor                                                               */
/* Initializes mouse hardware & variables.       Last Change: 16-APR-95 13:45*/
/*---------------------------------------------------------------------------*/
MouseDriver::MouseDriver()
{
	//printf("Loading Mouse Driver\n");
	_MouseInit();							//init HW of mouse
	shape = NULL;
	MouseX=640/2;
	MouseY=400/2;

	MouseSensitivityX = 1;
	MouseSensitivityY = 1;
	LastButtonStatus = LastDButton = LastUButton = 0;
}

MouseDriver::setShape(SHAPE* shp)
{
	shape = shp;
}

MouseDriver::Show()
{
	ReadMouse();
	putShape(MouseX, MouseY, shape[1]);
}


MouseDriver::SetPos(int x, int y)
{
	MouseX = LastXpos = x;
	MouseY = LastYpos = y;
}

MouseDriver::GetPos(int& x, int& y)
{
	ReadMouse();
	x = LastXpos = MouseX;
	y = LastYpos = MouseY;
}

MouseDriver::GetPos(short& x, short& y)
{
	ReadMouse();
	x = LastXpos = MouseX;
	y = LastYpos = MouseY;
}


MouseDriver::GetChange(int& x, int& y)
{
	ReadMouse();
	if(LastXpos != MouseX) x = MouseX;
	else x = 0;
	if(LastYpos != MouseY) y = MouseY;
	else y = 0;
}


BOOL MouseDriver::ButtonGoneDown()
{
	ReadMouse();

	if ( ((MouseButton & 1) == 1) && ((LastDButton & 1) == 0))
	{
		//Prof->mark("ButtonGoneDown(TRUE) ", (int) MouseButton, (int) LastButtonStatus);
		LastDButton = MouseButton;
		return (TRUE);
	}

	//Prof->mark("ButtonGoneDown(FALSE) ", (int) MouseButton, (int) LastButtonStatus);
	LastDButton = MouseButton;
	return (FALSE);
}

BOOL MouseDriver::ButtonGoneUp()
{
	ReadMouse();


	if ( ((MouseButton & 1) == 0) && ((LastUButton & 1) == 1))
	{
		//Prof->mark("ButtonGoneUp(TRUE) ", (int) MouseButton, (int) LastButtonStatus);
		LastUButton = MouseButton;
		return (TRUE);
	}

	//Prof->mark("ButtonGoneUp(FALSE) ", (int) MouseButton, (int) LastButtonStatus);
	LastUButton = MouseButton;
	return (FALSE);
}




MouseDriver::ReadMouse()
{
	_ReadMouse();

	MouseX += MouseXMotion / MouseSensitivityX;
	MouseY += MouseYMotion / MouseSensitivityY;

	if( MouseX > 640)
		MouseX = 640;

	if( MouseX < 0)
		MouseX = 0;

	if( MouseY > 400)
		MouseY = 400;

	if( MouseY < 0)
		MouseY = 0;

	//if(shape && InGraphics)
	//	putShape(MouseX, MouseY, shape[1]);
}


MouseDriver::WaitReleaseButton()
{
	while(MouseButton!=0)
	{
		_ReadMouse();
	}
}

MouseDriver::WaitMouseClick()
{
	while(MouseButton==0)
	{
		_ReadMouse();
	}
	while(MouseButton!=0)
	{
		_ReadMouse();
	}
}




