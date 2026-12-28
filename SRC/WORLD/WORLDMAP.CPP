
#include "tb.h"


WNodeInfoWin *InfoWin;
PlayerInfoWin *PInfoWin;

static int	CurrentShape = -1;		//none selected
static int	CurrentFrame = -1;		//none selected
static int CurrentZ = 0, EditXo=0, EditYo=0, EditZo=0;
static BOOL ClearScreen = TRUE;
static BOOL ShowBBox = FALSE;
static int opmx=0, opmy=0, mx=0, my=0;

WPoint mwp(0,0,0);
SPoint msp;




WorldMap::WorldMap() :
	Window(0, 0, 640, 400)
{
	framed = FALSE;
	MapDrawHead = MapDrawTail = 0;
	YPointersHead = YPointersTail = 0;

	ScreenStart.x = -320;
	ScreenStart.y = -32;

	TypeFlags = (TypeFlagEntry*) Res->Get("TypeFlags");

	Player = 0;

	InfoWin = new WNodeInfoWin(20,20);
	PInfoWin = new PlayerInfoWin(20,20);
	insert(InfoWin);
	insert(PInfoWin);
	PInfoWin->Hide();
	StatusLine = new StatusLineWindow;
	insert(StatusLine);

	ChangedBounds = new BoundStack(128);
	PPChangedBounds = new BoundStack(128);
	OptChangedBounds = new BoundStack(256);
	ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
					ScreenStart.y, ScreenStart.y+SCREENMAXY ));


}


WorldMap::~WorldMap()
{
	if (TypeFlags)
		delete TypeFlags;
	DisposeMap();

	delete ChangedBounds;
	delete PPChangedBounds;
	delete OptChangedBounds;

	Window::~Window;
}


YPointer *WorldMap::UpdateYPointers(MapNode *worknode)
{
	MapNode *searchnode;

	if(YPointersHead)
	{
		for(YPointer *yp = YPointersHead; yp; yp = yp->Next)
		{
			if(yp->y == worknode->wp.y)		//already there?
			{
				yp->RefCnt++;
				if( worknode->wp.x < yp->Node->wp.x ||
				    (worknode->wp.x == yp->Node->wp.x &&
					worknode->wp.z < yp->Node->wp.z))
				{
					yp->Node = worknode;
					yp->y = worknode->wp.y;
				}
				return yp;
			}

			if(yp->y > worknode->wp.y)
			{
				YPointer *nyp = new YPointer;			//insert BEFORE yp
				nyp->Next = yp;
				if(!(nyp->Prev = yp->Prev))
					YPointersHead = nyp;
				else
					yp->Prev->Next = nyp;
				yp->Prev = nyp;
				nyp->Node = worknode;
				nyp->y = worknode->wp.y;
				nyp->RefCnt = 1;
				return nyp;
			}
		}
		YPointer *nyp = new YPointer;			//insert after last
		YPointersTail->Next = nyp;
		nyp->Prev = YPointersTail;
		nyp->Next = 0;
		YPointersTail = nyp;
		nyp->Node = worknode;
		nyp->y = worknode->wp.y;
		nyp->RefCnt = 1;
		return nyp;

	}
	else
	{
		YPointersHead = new YPointer;
		YPointersHead->Next =
		YPointersHead->Prev = 0;
		YPointersHead->Node =  worknode;
		YPointersHead->y =  worknode->wp.y;
		YPointersHead->RefCnt = 1;
		return YPointersHead;
	}
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 04-MAY-95 22:11 */
/* InsertNode                                                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
void WorldMap::InsertNode(WPoint& wp, SHPHANDLE Shape, USHORT Frame, NodeTypes type)
{
	MapNode *worknode = new MapNode;

	worknode->wp = wp;
	worknode->Shape = Shape;
	worknode->Frame = Frame;
	worknode->NodeType = type;
	InsertNode(worknode, UpdateYPointers(worknode)->Node);

}



void WorldMap::InsertNode(MapNode *worknode, MapNode *from)
{
	MapNode *searchnode;

	if(MapDrawHead)
	{
		//map already contains some nodes, search for position
		for(searchnode = MapDrawHead; searchnode; searchnode=searchnode->Next)
		{
			if( searchnode->wp.y >  worknode->wp.y   )
				break;
			if(	searchnode->wp.y == worknode->wp.y &&
				searchnode->wp.x >  worknode->wp.x   )
				break;
			if(	searchnode->wp.y == worknode->wp.y &&
				searchnode->wp.x == worknode->wp.x &&
				searchnode->wp.z >  worknode->wp.z   )
				break;
		}
		//not at end of map?
		if(searchnode)
		{
			//insert BEFORE searchnode
			worknode->Next = searchnode;
			if(!(worknode->Prev = searchnode->Prev))
				MapDrawHead = worknode;		//if insert before 1st, update Head
			else
				searchnode->Prev->Next = worknode;
			searchnode->Prev = worknode;
		}
		else
		{
			//insert after last node
			MapDrawTail->Next = worknode;
			worknode->Prev = MapDrawTail;
			worknode->Next = NULL;
			MapDrawTail = worknode;
		}
	}
	else
	{
		//inserting to empty map
		MapDrawHead = MapDrawTail = worknode;
		worknode->Prev = worknode->Next = NULL;
	}
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 04-MAY-95 22:11 */
/* SearchNode                                                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
MapNode *WorldMap::SearchNode(WPoint& wp)
{
	MapNode *searchnode;

	if(MapDrawHead)
	{
		for(searchnode = MapDrawHead; searchnode; searchnode=searchnode->Next)
		{
			if(	searchnode->wp.y == wp.y &&
				searchnode->wp.x == wp.x &&
				searchnode->wp.z == wp.z   )
				break;
		}
		if(searchnode)
		{
			return searchnode;
		}
		else
		{
			return 0;
		}
	}
	else
	{
		//map is empty
		return 0;
	}
}


int WorldMap::CountNodes(MapNode *node)
{
	MapNode *countnode;
	int		count = 0;

	for(countnode = node; countnode; countnode = countnode->Next)
	{
		if( countnode->wp == node->wp)
			count++;
		else
			break;
	}
	return count;
}


void WorldMap::SwapNodes(MapNode *p1, MapNode *p2)
{
	if(p1->Next == p2)
	{
		p2->Prev = p1->Prev;
		p1->Prev = p2;
		if(p2->Next)
			p2->Next->Prev = p1;
		else
			MapDrawTail = p1;
		if(p2->Prev)
			p2->Prev->Next = p2;
		else
			MapDrawHead = p2;
		p1->Next = p2->Next;
		p2->Next = p1;
		return;
	}

	if(p2->Next == p1)
	{
		p1->Prev = p2->Prev;
		p2->Prev = p1;

		if(p1->Next)
			p1->Next->Prev = p2;
		else
			MapDrawTail = p2;

		if(p1->Prev)
			p1->Prev->Next = p1;
		else
			MapDrawHead = p1;

		p2->Next = p1->Next;
		p1->Next = p2;
		return;
	}

	if(p2->Next)
		p2->Next->Prev = p1;
	else
		MapDrawTail = p1;

	if(p1->Next)
		p1->Next->Prev = p2;
	else
		MapDrawTail = p2;

	if(p1->Prev)
		p1->Prev->Next = p2;
	else
		MapDrawHead = p2;

	if(p2->Prev)
		p2->Prev->Next = p1;
	else
		MapDrawHead = p1;

	MapNode *tmp = p1->Prev;
	p1->Prev = p2->Prev;
	p2->Prev = tmp;
	tmp = p2->Next;
	p2->Next = p1->Next;
	p1->Next = tmp;

}



void WorldMap::SortMap()
{
	MapNode	*rnode, *dnode;
	BOOL	swapped = FALSE;
	TypeFlagEntry	*TFr, *TFd;

	//Prof->mark("SortMap()");
	dnode = MapDrawHead;
	do
	{
		int xd = dnode->wp.x;
		int yd = dnode->wp.y;
		int	zd = dnode->wp.z;
		TFd = &TypeFlags[dnode->Shape];

		int xde = xd - TFd->xsize;
		int yde = yd - TFd->ysize;
		int zde = zd + TFd->zsize;

		//Prof->mark("\r\n dnode", dnode->wp);
		//Prof->mark(" dnode Bound (xd,yd)", xd, yd);
		//Prof->mark(" dnode (shp,frm)", (int)dnode->Shape, (int)dnode->Frame);

		for(rnode = dnode->Next; rnode; rnode = rnode->Next)
		{
			TFr = &TypeFlags[rnode->Shape];

			int xr = rnode->wp.x;
			int yr = rnode->wp.y;
			int	zr = rnode->wp.z;
			int xre = xr - TFr->xsize;
			int yre = yr - TFr->ysize;
			int zre = zr + TFr->zsize;

			//Prof->mark("\r\n  rnode", rnode->wp);
			//Prof->mark("  rnode Bound (xre,yre)", xre, yre);
			//Prof->mark("  rnode (shp,frm)", (int)rnode->Shape, (int)rnode->Frame);

			if(zr < zde && yre < yd ) //refnode is behind drawnode = can overlap
			{
				if(zre > zd) //it's wall
				{
					if( xr < xd )
					{
						//will overlap - swap
						//Prof->mark("   Swapping rnode(wall)/dnode");
						SwapNodes(rnode,dnode);
						//CheckMap();
						dnode=rnode;
						//Prof->mark("  dnode", dnode->wp);
						//Prof->mark("  dnode Bound (xd,yd)", xd, yd);
						//Prof->mark("  dnode (shp,frm)", (int)dnode->Shape, (int)dnode->Frame);
						swapped = TRUE;
						//Prof->DumpWorldMap();
						break;
					}
					continue;
				}
				//it's not wall
				if(xre < xd)
				{
					//Prof->mark("   Swapping rnode(floor)/dnode");
					SwapNodes(rnode,dnode);
					//CheckMap();
					dnode=rnode;
					//Prof->mark("  dnode", dnode->wp);
					//Prof->mark("  dnode Bound (xd,yd)", xd, yd);
					//Prof->mark("  dnode (shp,frm)", (int)dnode->Shape, (int)dnode->Frame);
					swapped = TRUE;
					//Prof->DumpWorldMap();
					break;
				}
			}
		}
		if(swapped == FALSE)
			dnode = dnode->Next;
		else
			swapped = FALSE;

	} while (dnode);
}

int WorldMap::CheckMap()
{
	MapNode *checknode, *lastnode;
	int count=0;

	if(MapDrawHead)
	{
		if(MapDrawHead->Prev)
			Error(errWmapHead, EMARK);

		for(checknode = MapDrawHead; checknode; checknode=checknode->Next)
		{
			if(checknode->Prev)
			{
				if(checknode->Prev != lastnode)
					Error(errWmapLink, EMARK);
			}
			else
			{
				if(checknode != MapDrawHead)
					Error(errWmapLink,EMARK);	//node->prev==0 but !=head
			}

			lastnode = checknode;
			count++;

		}
	}
	else
	{
		if(MapDrawTail)
			Error(errWmapTail, EMARK);
	}
	return count;

}


void WorldMap::DisposeMap()
{
	MapNode *wnode, *nnode;

	if(MapDrawHead)
	{
		for(wnode = MapDrawHead; wnode; wnode=nnode)
		{
			nnode=wnode->Next;
			if(wnode->NodeType == nodeTile)
				delete wnode;
		}
	}

	MapDrawHead = MapDrawTail = 0;

	if(YPointersHead)
	{
		YPointer *ypn;
		for(YPointer *yp = YPointersHead; yp; yp=ypn)
		{
			ypn = yp->Next;
			delete yp;
		}
	}
	YPointersHead = YPointersTail = 0;
}



inline WorldMap::ShowNode(MapNode *current)
{
	SPoint sp;
	WorldToScreen(current->wp, sp);
	SHAPE *shp = Res->GetShape(current->Shape);
	if(current->Frame+1 > (UINT) shp[0])
		Error(errBadFrameNo, EMARK);
	BITMAP *bmp = shp[current->Frame+1];
	sp-=ScreenStart;

	for(int Csp=0; Csp < OptChangedBounds->BoundSP; Csp++)
	{
		OptChangedBounds->SetBounds(Csp);
		putShape(sp.x, sp.y, bmp);
	}
}




// (WPoint) StartDraw = (SPoint)ScreenStart.x+640
//   walk & draw wx, until (SP(WP(x+maxx)).x) <= 640+ScreenStart.x
//   skip rest of x to begin of next y
//   skip to  SP(WP(x-maxx)).x) >= SPScreenStart.x
// loop until after xskip is SP(WP(y+maxy)).y <= 400+ScreenStart.y

//$$$

virtual void WorldMap::show()
{
	MapNode	*rnode, *dnode;
	BOOL	swapped = FALSE;
	TypeFlagEntry	*TFr, *TFd;

	//Prof->mark("WorldMap::show()");
	OptChangedBounds->Join(*ChangedBounds, *PPChangedBounds);
	OptChangedBounds->ScreenStart = ScreenStart;
	PushClipBounds(0,0,0,0);

	if(dnode = MapDrawHead)
	do
	{
		int xd = dnode->wp.x;
		int yd = dnode->wp.y;
		int	zd = dnode->wp.z;
		TFd = &TypeFlags[dnode->Shape];

		int xde = xd - TFd->xsize;
		int yde = yd - TFd->ysize;
		int zde = zd + TFd->zsize;

		//Prof->mark("  dnode", dnode->wp);
		//Prof->mark("  dnode Bound (xd,yd,zd)", xd, yd,zd);
		//Prof->mark("  dnode (shp,frm)", (int)dnode->Shape, (int)dnode->Frame);

		for(rnode = dnode->Next; rnode; rnode = rnode->Next)
		{
			TFr = &TypeFlags[rnode->Shape];

			int xr = rnode->wp.x;
			int yr = rnode->wp.y;
			int	zr = rnode->wp.z;
			int xre = xr - TFr->xsize;
			int yre = yr - TFr->ysize;
			int zre = zr + TFr->zsize;

			if(zr < zde && yre < yd ) //refnode is behind drawnode = can overlap
			{
				if(zre > zd) //it's wall
				{
					if( xre < xde && yre < yd)
					{
						SwapNodes(rnode,dnode);
						dnode=rnode;
						swapped = TRUE;
						break;
					}
					continue;
				}
				if(xre < xd) //it's not wall
				{
					SwapNodes(rnode,dnode);
					dnode=rnode;
					swapped = TRUE;
					break;
				}
			}
		}
		if(swapped == FALSE)
		{
			ShowNode(dnode);
			dnode = dnode->Next;
		}
		else
			swapped = FALSE;

	} while (dnode);


	PopClipBounds();
	BoundStack *tmpstk = PPChangedBounds;
	PPChangedBounds = ChangedBounds;
	ChangedBounds = tmpstk;
	ChangedBounds->BoundSP = 0;

	if(Player && ShowBBox)
		DrawBoundBox();

	if(!InfoWin->hidden)
	{
		mouse.GetPos(msp.x, msp.y);
		msp+=ScreenStart;
		ScreenToWorld(msp, mwp);
		mwp.x &= ~0x7f;
		mwp.y &= ~0x7f;
		mwp.z = CurrentZ;

		mwp.x += EditXo;
		mwp.y += EditYo;
		mwp.z += EditZo;

		dnode = SearchNode(mwp);
		int xe=0,ye=0,ze=0;
		if(dnode)
		{
			InfoWin->count = CountNodes(dnode);
			xe = mwp.x - TypeFlags[dnode->Shape].xsize;
			ye = mwp.y - TypeFlags[dnode->Shape].ysize;
			ze = mwp.z + TypeFlags[dnode->Shape].zsize;
		}
		else
			InfoWin->count = 0;
		InfoWin->Set(mwp, xe,ye,ze);

		WorldToScreen(mwp,msp);
		if(CurrentFrame >= 0 && CurrentShape >= 0 && !ClearScreen)
		ChangedBounds->Push(Bound( msp.x+Res->GetShape(CurrentShape)[CurrentFrame+1]->xoffset,
								   msp.x+Res->GetShape(CurrentShape)[CurrentFrame+1]->xoffset+Res->GetShape(CurrentShape)[CurrentFrame+1]->xsize,
								   msp.y+Res->GetShape(CurrentShape)[CurrentFrame+1]->yoffset,
								   msp.y+Res->GetShape(CurrentShape)[CurrentFrame+1]->yoffset+Res->GetShape(CurrentShape)[CurrentFrame+1]->ysize
								 )
						   );
		msp-=ScreenStart;
		if(CurrentFrame >= 0 && CurrentShape >= 0)
			putShape(msp.x, msp.y, Res->GetShape(CurrentShape)[CurrentFrame+1]);
		mwp.z = 0;
		WorldToScreen(mwp,msp);
		if(!ClearScreen)
		ChangedBounds->Push(Bound( msp.x+mouse.shape[2]->xoffset,
								   msp.x+mouse.shape[2]->xoffset+mouse.shape[2]->xsize,
								   msp.y+mouse.shape[2]->yoffset,
								   msp.y+mouse.shape[2]->yoffset+mouse.shape[2]->ysize
								 )
						   );
		msp-=ScreenStart;
		putShape(msp.x, msp.y, mouse.shape[2]);
	}

	Window::show();
}



void WorldMap::DrawBoundBox()
{
	SHPHANDLE shp = Player->node.Shape;

	WPoint lfwp, llwp, lrwp, lbwp;
	WPoint ufwp, ulwp, urwp, ubwp;

	SPoint lfsp, llsp, lrsp, lbsp;
	SPoint ufsp, ulsp, ursp, ubsp;

	int xs = TypeFlags[shp].xsize;
	int ys = TypeFlags[shp].ysize;
	int zs = TypeFlags[shp].zsize;


	lfwp = Player->node.wp;
	lbwp = Player->node.wp;
	llwp = Player->node.wp;
	lrwp = Player->node.wp;

	llwp.x -= xs;
	lrwp.y -= ys;
	lbwp.x -= xs;
	lbwp.y -= ys;


	WorldToScreen(lfwp,lfsp);
	WorldToScreen(llwp,llsp);
	WorldToScreen(lrwp,lrsp);
	WorldToScreen(lbwp,lbsp);

	lfsp-=ScreenStart;
	llsp-=ScreenStart;
	lrsp-=ScreenStart;
	lbsp-=ScreenStart;

	line(lfsp.x, lfsp.y, llsp.x, llsp.y, 7);
	line(lfsp.x, lfsp.y, lrsp.x, lrsp.y, 7);
	line(lbsp.x, lbsp.y, llsp.x, llsp.y, 7);
	line(lbsp.x, lbsp.y, lrsp.x, lrsp.y, 7);


	ufwp = Player->node.wp;
	ubwp = Player->node.wp;
	ulwp = Player->node.wp;
	urwp = Player->node.wp;

	ufwp.z+=zs;
	ubwp.z+=zs;
	ulwp.z+=zs;
	urwp.z+=zs;

	ulwp.x -= xs;
	urwp.y -= ys;
	ubwp.x -= xs;
	ubwp.y -= ys;


	WorldToScreen(ufwp,ufsp);
	WorldToScreen(ulwp,ulsp);
	WorldToScreen(urwp,ursp);
	WorldToScreen(ubwp,ubsp);

	ufsp-=ScreenStart;
	ulsp-=ScreenStart;
	ursp-=ScreenStart;
	ubsp-=ScreenStart;

	line(ufsp.x, ufsp.y, ulsp.x, ulsp.y, 7);
	line(ufsp.x, ufsp.y, ursp.x, ursp.y, 7);
	line(ubsp.x, ubsp.y, ulsp.x, ulsp.y, 7);
	line(ubsp.x, ubsp.y, ursp.x, ursp.y, 7);

	line(lfsp.x, lfsp.y, ufsp.x, ufsp.y, 7);
	line(lbsp.x, lbsp.y, ubsp.x, ubsp.y, 7);
	line(llsp.x, llsp.y, ulsp.x, ulsp.y, 7);
	line(lrsp.x, lrsp.y, ursp.x, ursp.y, 7);


}



/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* RedrawAll                                                                 */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void WorldMap::RedrawAll()
{

	if(owner)							//only topmost window redraws all
		owner->RedrawAll();
	else
	{
		if(ClearScreen)
		{
			cls(0);
			ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
							ScreenStart.y, ScreenStart.y+SCREENMAXY ));
		}
		show();


		mouse.Show();
		if(!ClearScreen)
		ChangedBounds->Push(Bound( mouse.MouseX+ScreenStart.x+mouse.shape[1]->xoffset,
								   mouse.MouseX+ScreenStart.x+mouse.shape[1]->xoffset+mouse.shape[1]->xsize,
								   mouse.MouseY+ScreenStart.y+mouse.shape[1]->yoffset,
								   mouse.MouseY+ScreenStart.y+mouse.shape[1]->yoffset+mouse.shape[1]->ysize
								 )
						   );
	}
}




/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* handleEvent                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual void WorldMap::handleEvent( Event& event )
{

	if( event.what == evVsync && Player)
	{
		Event PlayerEvent;
		if( PlayerEvent.GetPlayerCtrlEvent())
			Player->handleEvent(PlayerEvent);

		Player->handleEvent(event);
	}

	//PInfoWin->Set(*Player);

	Window::handleEvent(event);			//childs first!

	if( event.what == evKeyDown )
	{
		if (KeyboardMap[keyLAlt]==1 && KeyboardMap[keyCtrl]==0)
		{
			switch(event.key.keyCode)
			{
				case keyX :
							event.what = evCommand;
							event.message.command = cmQuit;
							putEvent(event);
							break;

				case keyS:			SortMap();
									break;


				case keyLeft:		ScreenStart.x-=16;
									ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
													ScreenStart.y, ScreenStart.y+SCREENMAXY ));
									break;

				case keyRight:		ScreenStart.x+=16;
									ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
													ScreenStart.y, ScreenStart.y+SCREENMAXY ));
									break;

				case keyUp:			ScreenStart.y-=16;
									ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
													ScreenStart.y, ScreenStart.y+SCREENMAXY ));
									break;

				case keyDown:		ScreenStart.y+=16;
									ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
													ScreenStart.y, ScreenStart.y+SCREENMAXY ));
									break;

			}
		}

		if (KeyboardMap[keyCtrl]==0 && KeyboardMap[keyLAlt]==0)
//NO Ctrl keycodes --------------------
		{
			switch(event.key.keyCode)
			{

				case keyPageUp:		CurrentZ+=124; break;
				case keyPageDown:	CurrentZ-=124; break;


				case keyF5:
				{
					int tmp;
					ShpChooseWin *w = new ShpChooseWin(10, 10);
					tmp = w->execute();
					delete w;
					if (tmp >= 0)
					{
						CurrentShape = tmp;
						ShapeWin *wf = new ShapeWin(0, 0, 620, 360, tmp);
						tmp = wf->execute();
						delete wf;

						if (tmp >= 0)
							CurrentFrame = tmp;
					}

					ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
									ScreenStart.y, ScreenStart.y+SCREENMAXY ));
					break;
				}

				case keyF9:		PInfoWin->FlipHide(); break;
				case keyF10:	InfoWin->FlipHide(); break;
				case keyF12:	ClearScreen=ClearScreen?FALSE:TRUE; break;
			}
		}
		else if (KeyboardMap[keyCtrl]==1 && KeyboardMap[keyLAlt]==0)
//CTRL keycodes ------------------------------------------
		{
			switch(event.key.keyCode)
			{

				case keyLeft:		EditYo-=8;
									break;
				case keyRight:		EditYo+=8;
									break;
				case keyUp:			EditXo-=8;
									break;
				case keyDown:		EditXo+=8;
									break;
				case keyHome:		EditZo+=4;
									break;
				case keyEnd:		EditZo-=4;
									break;
				case keyO:
				{
					ShpChooseWin *w = new ShpChooseWin(10, 10);
					int from = w->execute();
					delete w;

					w = new ShpChooseWin(10, 10);
					int to = w->execute();
					delete w;

					if (from >= 0 && to >= from)
					{
						OffsAdjWin *wf = new OffsAdjWin(0, 0, from, to);
						int tmp = wf->execute();
						wf->Dump("MAN.OFS");
						delete wf;

					}
					ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
									ScreenStart.y, ScreenStart.y+SCREENMAXY ));
					break;
				}

				case keyM:
				{
					int from = Res->GetShapeHandle("MAN_A");
					int to = Res->GetShapeHandle("MAN_L");
					//ShpChooseWin *w = new ShpChooseWin(10, 10);
					//from = w->execute();
					//delete w;
					if (from >= 0)
					{
						OffsAdjWin *wf = new OffsAdjWin(0, 0, from, to);
						int tmp = wf->execute();
						wf->Dump("MAN.OFS");
						delete wf;

					}
					ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
									ScreenStart.y, ScreenStart.y+SCREENMAXY ));
					break;
				}

				/*
				case keyPageUp:		if (++Gamma > (int) Palette[0])
										Gamma = (int) Palette[0];
									SetPal(Palette[Gamma], 0, 255, TRUE);
									break;

				case keyPageDown:	if (--Gamma < 1)
										Gamma = 1;
									SetPal(Palette[Gamma], 0, 255, TRUE);
									break;
				*/


				case keyS:			SaveMap("work.map");
									break;

				case keyL:			LoadMap("work.map");
									Player = new ObjPlayer;
									//NPC = new Object;
									ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
													ScreenStart.y, ScreenStart.y+SCREENMAXY ));
									break;

				case keyD:			DumpMap("work.dmp");
									break;

				case keyB:			ShowBBox=ShowBBox?FALSE:TRUE; break;
			}
		}
	}

	if( event.what == evMouseDown )
	{
		if(CurrentFrame >= 0 && CurrentShape >= 0 && !InfoWin->hidden)
		{
			mwp.z = CurrentZ;
			InsertNode(mwp, CurrentShape, CurrentFrame, nodeTile);
			CheckMap();
			ChangedBounds->Push(Bound( ScreenStart.x, ScreenStart.x+SCREENMAXX,
							ScreenStart.y, ScreenStart.y+SCREENMAXY ));
		}
	}

}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* execute                                                                   */
/*                                                                           */
/*---------------------------------------------------------------------------*/
virtual int WorldMap::execute()
{
   Event e;

	endState = -1;					//false = do not end
	do
	{
   	getEvent( e );
   	handleEvent( e );

	} while( endState != cmQuit );
	return endState;
}

