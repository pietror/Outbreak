
#include "tb.h"



/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* ShpFrameWin Constructor (SHPHANDLE)                                       */
/*                                                                           */
/*---------------------------------------------------------------------------*/
ShpFrameWin::ShpFrameWin(int inx, int iny, int inshp, int infrm) :
	Window(inx, iny, 1,1 )
{
	Type = winShapeFrame;
	shapenum = inshp;
	framenum = infrm;
	//xpos = inx;
	//ypos = iny;
	xsize = Res->GetShape(shapenum)[framenum+1]->xsize+2 + 2*BORDERSIZE;
	ysize = Res->GetShape(shapenum)[framenum+1]->ysize+2 + TOPBORDERSIZE + BORDERSIZE;
	framed = TRUE;
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* ShpFrameWin Constructor (name)                                            */
/*                                                                           */
/*---------------------------------------------------------------------------*/
ShpFrameWin::ShpFrameWin(int inx, int iny, char * inshpname, int infrm) :
	Window(inx, iny, 1,1 )
{
	Type = winShapeFrame;
	shapenum = Res->GetShapeHandle(inshpname);

	framenum = infrm;
	//xpos = inx;
	//ypos = iny;
	xsize = Res->GetShape(shapenum)[framenum+1]->xsize+2 + 2*BORDERSIZE;
	ysize = Res->GetShape(shapenum)[framenum+1]->ysize+2 + TOPBORDERSIZE + BORDERSIZE;
	framed = TRUE;
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* show                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void ShpFrameWin::show()
{
	BITMAP * bmp = Res->GetShape(shapenum)[framenum+1];

	//rectFill(phX(), phY(), xsize, ysize, 0);		//clear Window's interior
	putShape(phX()+1+BORDERSIZE-bmp->xoffset,
				phY()+1+TOPBORDERSIZE-bmp->yoffset,
				bmp);

	char *name = itoa(framenum,"    ",10);
	writeText(phX()+(xsize/2)-(strlen(name)*8/2), phY()-3, name, 7);
	Window::show();
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 01-MAY-95 00:59 */
/* handleEvent                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void ShpFrameWin::handleEvent( Event& event )
{
	Window::handleEvent(event);
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* ShapeWin Constructor                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
ShapeWin::ShapeWin(int inx, int iny, int inxs, int inys, char *inshpname) :
		Window(inx, iny, inxs, inys)
{
	ShapeWin::ShapeWin(inx, iny, inxs, inys, Res->GetShapeHandle(inshpname));
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* ShapeWin Constructor                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
ShapeWin::ShapeWin(int inx, int iny, int inxs, int inys, SHPHANDLE inshp) :
		Window(inx, iny, inxs, inys)
{
	Type = winShape;
	shapenum = inshp;
	totalframes = (int) Res->GetShape(shapenum)[0];

	int InsX=0, InsY=0, maxy=0;

	for(int i=0; i < totalframes; i++)
	{
		ShpFrameWin * wframe = new ShpFrameWin(InsX, InsY, shapenum, i);
		InsX += wframe->xsize;
		if(maxy < wframe->ysize)
			maxy = wframe->ysize;

		if(InsX > xsize)			//next insertion will be past right boundry
		{
			wframe->xpos = 0;
			InsX = wframe->xsize;
			InsY += maxy;
			maxy = 0;
			wframe->ypos = InsY;
		}

		insert(wframe);
	}
	insert(new WindowFrame());
}



/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* show                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void ShapeWin::show()
{
	rectFill(phX(), phY(), xsize, ysize, 0);		//clear Window's interior
	Window::show();
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 01-MAY-95 00:59 */
/* handleEvent                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void ShapeWin::handleEvent( Event& event )
{
	if( event.what == evKeyDown )
	{
		if (event.key.keyCode == keyRight)
		{
			if(FocusedChild->next)
				FocusedChild = FocusedChild->next;
			else
				FocusedChild = Childs;

			if (FocusedChild->Type != winShapeFrame)
				putEvent(event);
		}
		if (event.key.keyCode == keyLeft)
		{
			Window *tw = Childs;
			while(tw->next)
			{
				if(tw->next == FocusedChild)
					break;
				tw = tw->next;
			}

			FocusedChild = tw;

			if (Childs->next && FocusedChild->Type != winShapeFrame)
				putEvent(event);
		}
		if (event.key.keyCode == keyEnter)
		{
			endState = ((ShpFrameWin*)FocusedChild)->framenum;
		}
	}

	Window::handleEvent(event);
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* WindowFrame Constructor                                                   */
/*                                                                           */
/*---------------------------------------------------------------------------*/
WindowFrame::WindowFrame() :
		Window()
{
	Type = winFrame;
	shapenum = Res->GetShapeHandle("DIALOG");
	xframe = 0;						//xzigzag
	yframe = 1;						//yzigzag
	framewidth = 6;
	frameheight = 12;
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* show                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void WindowFrame::show()
{
	UINT x = owner->phX();
	UINT y = owner->phY();
	UINT xs = owner->xsize;
	UINT ys = owner->ysize;

	BITMAP * xbmp = Res->GetShape(shapenum)[xframe+1];
	BITMAP * ybmp = Res->GetShape(shapenum)[yframe+1];


	PushClipBounds(x, x+xs, y, y+ys);		//clip owner extens
	putShape( x, y, xbmp);					//top
	putShape( x, y, ybmp);					//left
	putShape( x+xs-framewidth+1, y, ybmp);	//right
	putShape( x, y+ys-framewidth, xbmp);	//bottom
	PopClipBounds();
	Window::show();
}


static int LastChoosedShape = 0;
static int LastChoosedStart = 0;


ShpChooseWin::ShpChooseWin(int inx, int iny) :
		Window(inx, iny, 200, 300)
{

	SelectedShape = LastChoosedShape;
	ListStartShape = LastChoosedStart;
	insert(new WindowFrame());
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* show                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void ShpChooseWin::show()
{
	if(hidden)
		return;

	rectFill(phX(), phY(), xsize, ysize, 0);		//clear Window's interior

	int cs = ListStartShape;
	int	cy = phY()+TOPBORDERSIZE;
	int lasty = phY()+ysize;

	for(;cs < Res->maxFiles && cy+16 < lasty; cs++, cy+=15)
	{
		if(*Res->ShapeCache[cs].name != '\0' && Res->IsShape(cs))
		{
			int FrmCnt = (int) Res->GetShape(cs)[0];

			sprintf(buf,"%3i³%-13.13s³%2i",
						cs,
						Res->ShapeCache[cs].name,
						FrmCnt

					);

			if(SelectedShape == cs)
			{
				rectFill(phX()+BORDERSIZE+5, cy, xsize-2*BORDERSIZE-10, 15, 7);
				writeText(phX()+BORDERSIZE+5, cy,buf,0);

			}
			else
			{
				writeText(phX()+BORDERSIZE+5, cy,buf,7);
			}
		}
	}



	Window::show();
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 01-MAY-95 00:59 */
/* handleEvent                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void ShpChooseWin::handleEvent( Event& event )
{
	if( event.what == evKeyDown )
	{
		switch(event.key.keyCode)
		{
			case keyEnter:
							endState = SelectedShape;
							break;

			case keyDown:
							if(KeyboardMap[keyCtrl]==1)
								ListStartShape++;
							SelectedShape++;
							break;
			case keyUp:
							if(KeyboardMap[keyCtrl]==1)
							if(--ListStartShape < 0)
								ListStartShape=0;
							if(--SelectedShape < 0)
								SelectedShape=0;
							break;
		}
	}

	LastChoosedShape = SelectedShape;
	LastChoosedStart = ListStartShape;

	Window::handleEvent(event);
}



OffsAdjWin::OffsAdjWin(int inx, int iny, SHPHANDLE from, SHPHANDLE to) :
		Window(inx, iny, 600, 350)
{

	From = from;
	To = to;
	Shape = From;
	Frame = 0;
	insert(new WindowFrame());
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* show                                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void OffsAdjWin::show()
{
	char buf[80];

	if(hidden)
		return;

	rectFill(phX(), phY(), xsize, ysize, 0);		//clear Window's interior

	//int	cy = phY()+TOPBORDERSIZE;
	//int lasty = phY()+ysize;

	sprintf(buf, "Shp:%2i Frm:%2i Xof:%4i Yof:%4i", Shape, Frame,
				Res->GetShape(Shape)[Frame+1]->xoffset,
				Res->GetShape(Shape)[Frame+1]->yoffset
			);


	writeText(phX()+BORDERSIZE+5, phY()+ysize-TOPBORDERSIZE-16 ,buf,7);

	putShape(phX()+(xsize/2), phY()+(ysize/2), Res->GetShape(Shape)[Frame+1]);
	line(phX(), phY()+(ysize/2), phX()+xsize-2*BORDERSIZE, phY()+(ysize/2), 7);
	line(phX()+(xsize/2), phY(), phX()+(xsize/2), phY()+ysize-TOPBORDERSIZE-BORDERSIZE, 7);

	Window::show();
}

void OffsAdjWin::Dump(char *fname)
{
	FILE *fo;

	fo=fopen(fname,"wt");

	for(int s=From; s<=To; s++)
	{
		for(int f=1; f<= (int) Res->GetShape(s)[0]; f++)
		{
			fprintf(fo, "Shp:%c Frm:%2i OFFSET\t%4i\t%4i\n",
					s-From+'A', f,
					(int) Res->GetShape(s)[f]->xoffset,
					(int) Res->GetShape(s)[f]->yoffset
				   );
		}
		fprintf(fo, "\n\n\n");
	}

	fclose(fo);
}



/*---------------------------------------------------------------------------*/
/*                                                  Created: 01-MAY-95 00:59 */
/* handleEvent                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void OffsAdjWin::handleEvent( Event& event )
{
	if( event.what == evKeyDown )
	{
		switch(event.key.keyCode)
		{


			case keyLeft:
							if(KeyboardMap[keyCtrl]==0 && KeyboardMap[keyAlt]==0)
							{
								if(--Frame < 0)
									Frame = (int) Res->GetShape(Shape)[0]-1;
							}
							else if(KeyboardMap[keyAlt]==0)
								Res->GetShape(Shape)[Frame+1]->xoffset--;

							if(KeyboardMap[keyAlt]==1)
								for(int s=From; s<=To; s++)
									for(int f=1; f<= (int) Res->GetShape(s)[0]; f++)
										Res->GetShape(s)[f]->xoffset--;

							break;

			case keyRight:
							if(KeyboardMap[keyCtrl]==0 && KeyboardMap[keyAlt]==0)
							{
								if(++Frame > (int) Res->GetShape(Shape)[0]-1)
									Frame = 0;
							}
							else if(KeyboardMap[keyAlt]==0)
								Res->GetShape(Shape)[Frame+1]->xoffset++;

							if(KeyboardMap[keyAlt]==1)
								for(int s=From; s<=To; s++)
									for(int f=1; f<= (int) Res->GetShape(s)[0]; f++)
										Res->GetShape(s)[f]->xoffset++;

							break;

			case keyUp:
							if(KeyboardMap[keyCtrl]==0 && KeyboardMap[keyAlt]==0)
							{
								if(++Shape > To)
									Shape = From;
							}
							else if(KeyboardMap[keyAlt]==0)
								Res->GetShape(Shape)[Frame+1]->yoffset--;
							if(KeyboardMap[keyAlt]==1)
								for(int s=From; s<=To; s++)
									for(int f=1; f<= (int) Res->GetShape(s)[0]; f++)
										Res->GetShape(s)[f]->yoffset--;

							break;
			case keyDown:
							if(KeyboardMap[keyCtrl]==0 && KeyboardMap[keyAlt]==0)
							{
								if(--Shape < From)
									Shape = To;
							}
							else if(KeyboardMap[keyAlt]==0)
								Res->GetShape(Shape)[Frame+1]->yoffset++;
							if(KeyboardMap[keyAlt]==1)
								for(int s=From; s<=To; s++)
									for(int f=1; f<= (int) Res->GetShape(s)[0]; f++)
										Res->GetShape(s)[f]->yoffset++;

							break;


		}
	}


	Window::handleEvent(event);
}

