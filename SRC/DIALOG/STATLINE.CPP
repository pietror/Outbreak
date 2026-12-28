#include "tb.h"

StatusLineWindow	*StatusLine;


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* StatusLineWindow Constructor                                              */
/*                                                                           */
/*---------------------------------------------------------------------------*/

StatusLineWindow::StatusLineWindow() :
		Window(0, 399-15, 640, 16)
		//framed (FALSE)
{
		Type = winStatLine;
		framed = FALSE;
		//next = NULL;
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* show                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void StatusLineWindow::show()
{
	rectFill(xpos, ypos, xsize, ysize, 7);		//clear Window's interior

	int mx, my;
	mouse.GetPos(mx, my);

   sprintf(line, "%02i:%02i:%02i:%02i³Frame #%04u³%3i/%3i fps³Skip:%2u³Mx%3i My:%3i³",
			(TotalTime.Get()/1000000/60/60) % 60,
			(TotalTime.Get()/1000000/60) % 60,
			(TotalTime.Get()/1000000) % 60,
			(TotalTime.Get()/10000) % 100,
			TotalPageFlips, fps, rfps, skip, mx, my );

	writeText(xpos, ypos, line, 0);
	Window::show();
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* RedrawAll                                                                 */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void StatusLineWindow::RedrawAll()
{
	if(owner)							//only topmost window redraws all
		owner->RedrawAll();
	else
	{
		show();
		//mouse.Show();
	}
}
