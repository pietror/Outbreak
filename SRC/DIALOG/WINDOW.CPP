

#include "tb.h"

static UINT EventShuffler = 0;



/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* Window Constructor                                                        */
/*                                                                           */
/*---------------------------------------------------------------------------*/
Window::Window(int inx, int iny, int inxs, int inys)
{
	Type = winNone;
	xpos = inx;
	ypos = iny;
	xsize = inxs;
	ysize = inys;
	framed = TRUE;
	next = Childs =	FocusedChild = owner = Exclusive = 0;
	hidden = FALSE;
}


virtual Window::~Window()
{
	Window *nextwin;
	for(Window* w = Childs; w!=NULL; w=nextwin)
	{
		nextwin=w->next;
		delete w;
	}
}

void DumpWindows(Window *root)
{
	printf ("Window %x (%i,%i,%i,%i)\n", root, root->xpos,root->ypos,root->xsize,root->ysize);
	for(Window* w = root->Childs; w!=NULL; w=w->next)
	{
		printf (" Child %x (%i,%i,%i,%i)\n", w, w->xpos,w->ypos,w->xsize,w->ysize);
		DumpWindows(w);
	}
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* Insert                                                                    */
/*                                                                           */
/*---------------------------------------------------------------------------*/
void Window::insert(Window *child)
{
	child->owner = this;
	Window* w = Childs;
	if(w)								//already owns something
	{
		while(w->next) w = w->next;		//get last
		w->next = child;				//append
	}
	else
		Childs = child;

	FocusedChild = child;				//make it current

	//child->insert(new WindowFrame());
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* TopMost                                                                   */
/*                                                                           */
/*---------------------------------------------------------------------------*/
Window* Window::topmost()
{
	Window *w = this;
	while(w->next) w = w->next;		//get last

	return(w);
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* phX                                                                       */
/*                                                                           */
/*---------------------------------------------------------------------------*/
int Window::phX()
{
	if(owner)	return xpos + owner->phX() + (framed?BORDERSIZE:0);
	else		return xpos + (framed?BORDERSIZE:0);
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* phY                                                                       */
/*                                                                           */
/*---------------------------------------------------------------------------*/
int Window::phY()
{
	if(owner)	return ypos + owner->phY() + (framed?TOPBORDERSIZE:0);
	else		return ypos + (framed?TOPBORDERSIZE:0);
}



/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* HasMouse                                                                  */
/*                                                                           */
/* Returns TRUE if supplied mouse event coordinates are within rectangular   */
/* area controlled by this window.                                           */
/*---------------------------------------------------------------------------*/
BOOL Window::HasMouse(Event& event)
{
	if(
		event.mouse.where.x >= phX() &&
		event.mouse.where.x <= phX() + xsize &&
		event.mouse.where.y >= phY() &&
		event.mouse.where.y <= phY() + ysize
	  )
		return TRUE;
	else
		return FALSE;
}


Window::Hide()
{
	hidden = TRUE;
}

Window::UnHide()
{
	hidden = FALSE;
}

Window::FlipHide()
{
	if(hidden)
		hidden=FALSE;
	else
		hidden=TRUE;
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* show                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void Window::show()
{
	if(owner)
		if(owner->FocusedChild == this)		//we are focused!
		{
			line(phX(), phY(), phX()+xsize-1, phY(), 7);
			line(phX(), phY()+ysize-1, phX()+xsize-1, phY()+ysize-1, 7);
			line(phX(), phY(), phX(), phY()+ysize-1, 7);
			line(phX()+xsize-1, phY(), phX()+xsize-1, phY()+ysize-1, 7);
		}

	for(Window* w = Childs; w!=NULL; w=w->next)
		w->show();
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* RedrawAll                                                                 */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void Window::RedrawAll()
{
	if(owner)							//only topmost window redraws all
		owner->RedrawAll();
	else
	{
		show();
		mouse.Show();
	}
}



/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* execute                                                                   */
/*                                                                           */
/*---------------------------------------------------------------------------*/
int Window::execute()
{
   Event e;

	endState = -1;					//false = do not end
	do
	{
   	getEvent( e );
   	handleEvent( e );
		//if(e.what == evCommand && e.message.command == cmClose)
		//	Remove(e.message.WinPtr);

	} while( endState == -1 );
	return endState;
}



/*---------------------------------------------------------------------------*/
/*                                                  Created: 01-MAY-95 03:30 */
/* Remove                                                                    */
/*                                                                           */
/* Removes (which) Window from window tree, if not found, returns FALSE...   */
/*---------------------------------------------------------------------------*/
virtual BOOL Window::Remove(Window * which)
{
	Window * tWin = Childs;
	Window * prevWin = NULL;

	while (tWin)
	{
		if (tWin != which)
			return tWin->Remove(which);
		else
		{
			if (prevWin)
				prevWin->next = tWin->next;
			else
				Childs = tWin->next;
			delete which;
			return TRUE;
		}
		prevWin = tWin;
		tWin = tWin->next;
	}
	return FALSE;
}



/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* getEvent                                                                  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
void Window::getEvent(Event& event)
{
	if( PendingEvent.what != evNothing )		//got new pending event
	{
   	event = PendingEvent;
   	PendingEvent.what = evNothing;				//clear pending event
	}
	else
	{
		if(++EventShuffler > 2) EventShuffler = 0;
		BOOL got;
		switch(EventShuffler)
		{
			case 0:	got = event.GetVsyncEvent(); break;
			case 1: got = event.GetMouseEvent(); break;
       	case 2: got = event.GetKeyEvent(); break;
		}
		if(!got) Idle();
	}
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* Idle                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void Window::Idle()
{

}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* handleEvent                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void Window::handleEvent( Event& event )
{
	if(hidden)
		return;

	if(Exclusive)
	{
		Exclusive->handleEvent(event);
		return;
	}


	if( event.what == evVsync )
	{
		PageFlip();
		RedrawAll();
		clearEvent(event);
		StatusLine->skip = event.vsync.skipped;
		StatusLine->show();
		return;
	}

	if( event.what == evKeyDown )
	{
		if (event.key.keyCode == keyEsc )
		{
			event.what = evCommand;
			event.message.command = cmClose;
			event.message.WinPtr = this;
		}

		//mouse click emulation
		if (event.key.keyCode == keyEnter && KeyboardMap[keyLCtrl]==1)
		{
			event.what = evMouseDown;
			mouse.GetPos(event.mouse.where.x, event.mouse.where.y);
			//putEvent(event);
		}

	}
	if( event.what & evMouse )					//any mouse event?
	{
		if(event.what == evMouseDown)			//clicks focus respective window
		{
			if(HasMouse(event))					//click on ourselves?
				if(owner)						//are we sub-window?
					owner->FocusedChild = this;	//select ourselve
		}

		//route click event to appropriate child
		Window * tWin = Childs;
		while (tWin)
		{
			if (tWin->HasMouse(event))
			{
				tWin->handleEvent(event);
				break;
			}
			tWin = tWin->next;
		}
		return;								//event has been handled by child
	}

	if(FocusedChild)
		FocusedChild->handleEvent(event);		//pass event to focused child


	if( event.what == evCommand && event.message.command == cmClose )
		endState = cmClose;

	if( event.what == evCommand && event.message.command == cmQuit )
		endState = cmQuit;

}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* clearEvent                                                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
void Window::clearEvent( Event& event )
{
	event.what = evNothing;
	event.message.infoPtr = this;
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* putEvent                                                                  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
void Window::putEvent( Event& event )
{
	PendingEvent = event;				//put event for next run
}



