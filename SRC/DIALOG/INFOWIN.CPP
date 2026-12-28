
#include "tb.h"


WNodeInfoWin::WNodeInfoWin(int inx, int iny) :
		Window(inx, iny, 130, 100)
{

	x=y=z=xe=ye=ze=0;
	insert(new WindowFrame());
	dragging = FALSE;
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* show                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void WNodeInfoWin::show()
{
	if(hidden)
		return;

	rectFill(phX(), phY(), xsize, ysize, 0);		//clear Window's interior

	sprintf(buf,"X:%3i,%3i",x, xe);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+5,buf,7);

	sprintf(buf,"Y:%3i,%3i",y, ye);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+20,buf,7);

	sprintf(buf,"Z:%3i,%3i",z, ze);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+35,buf,7);

	sprintf(buf,"Nodes:%3i",count);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+50,buf,7);

	Window::show();
}

WNodeInfoWin::Set(WPoint& wp, int ixe, int iye, int ize)
{
	x=wp.x;
	y=wp.y;
	z=wp.z;
	xe=ixe;
	ye=iye;
	ze=ize;
}




/*---------------------------------------------------------------------------*/
/*                                                  Created: 01-MAY-95 00:59 */
/* handleEvent                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void WNodeInfoWin::handleEvent( Event& event )
{
	if( event.what == evMouseDown )
	{
		dragging = TRUE;
		owner->Exclusive = this;
		dragorigin = event.mouse.where;

		//Prof->mark("Dragging started ", event.mouse.where);

		clearEvent(event);
	}

	if( event.what == evMouseUp )
	{
		dragging = FALSE;
		owner->Exclusive = 0;
		//Prof->mark("Dragging stopped ", event.mouse.where);
		clearEvent(event);
	}

	if( event.what == evMouseMove && dragging == TRUE)
	{
		//Prof->mark("Dragging from ", (int)xpos, (int)ypos);
		xpos += event.mouse.where.x - dragorigin.x;
		ypos += event.mouse.where.y - dragorigin.y;
		//Prof->mark("Dragging to ", (int)xpos, (int)ypos);
		dragorigin = event.mouse.where;

		if (xpos <0) xpos = 0;
		if (ypos <0) ypos = 0;

		if (xpos+xsize+BORDERSIZE > 640) xpos = 640-xsize-BORDERSIZE;
		if (ypos+ysize+TOPBORDERSIZE > 400) ypos = 400-ysize-TOPBORDERSIZE;

		clearEvent(event);
	}



	Window::handleEvent(event);
}

PlayerInfoWin::PlayerInfoWin(int inx, int iny) :
		Window(inx, iny, 130, 200)
{

	x=y=z=ze=ye=ze=0;
	insert(new WindowFrame());
	dragging = FALSE;
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* show                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void PlayerInfoWin::show()
{
	if(hidden)
		return;

	rectFill(phX(), phY(), xsize, ysize, 0);		//clear Window's interior

	sprintf(buf,"  X:%3i,%3i",x, xe);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+5,buf,7);

	sprintf(buf,"  Y:%3i,%3i",y, ye);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+20,buf,7);

	sprintf(buf,"  Z:%3i,%3i",z, ze);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+35,buf,7);

	sprintf(buf,"Shp:%3i", Shape);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+50,buf,7);

	sprintf(buf,"Frm:%3i", Frame);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+65,buf,7);

	sprintf(buf,"Dir:%3i", Dir);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+80,buf,7);

	sprintf(buf,"Phs:%3i", Phase);
	writeText(phX()+BORDERSIZE+5, phY()+TOPBORDERSIZE+95,buf,7);


	Window::show();
}

void PlayerInfoWin::Set(Object& obj)
{
	x = obj.node.wp.x;
	y = obj.node.wp.y;
	z = obj.node.wp.z;
	Shape = obj.node.Shape;
	Frame = obj.node.Frame;
	xe = x - World->TypeFlags[Shape].xsize;
	ye = y - World->TypeFlags[Shape].ysize;
	ze = z + World->TypeFlags[Shape].zsize;
	Dir = obj.Dir;
	Phase = obj.Phase;

}




/*---------------------------------------------------------------------------*/
/*                                                  Created: 01-MAY-95 00:59 */
/* handleEvent                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void PlayerInfoWin::handleEvent( Event& event )
{
	if( event.what == evMouseDown )
	{
		dragging = TRUE;
		owner->Exclusive = this;
		dragorigin = event.mouse.where;

		//Prof->mark("Dragging started ", event.mouse.where);

		clearEvent(event);
	}

	if( event.what == evMouseUp )
	{
		dragging = FALSE;
		owner->Exclusive = 0;
		//Prof->mark("Dragging stopped ", event.mouse.where);
		clearEvent(event);
	}

	if( event.what == evMouseMove && dragging == TRUE)
	{
		//Prof->mark("Dragging from ", (int)xpos, (int)ypos);
		xpos += event.mouse.where.x - dragorigin.x;
		ypos += event.mouse.where.y - dragorigin.y;
		//Prof->mark("Dragging to ", (int)xpos, (int)ypos);
		dragorigin = event.mouse.where;

		if (xpos <0) xpos = 0;
		if (ypos <0) ypos = 0;

		if (xpos+xsize+BORDERSIZE > 640) xpos = 640-xsize-BORDERSIZE;
		if (ypos+ysize+TOPBORDERSIZE > 400) ypos = 400-ysize-TOPBORDERSIZE;

		clearEvent(event);
	}



	Window::handleEvent(event);
}


