
#include "tb.h"



Object::Object()
{
	node.Prev = 0;
	node.Next = 0;

	node.wp.x = 560;
	LongX = 560*128*32;

	node.wp.y = 712;
	LongY = 712*128*32;

	node.wp.z = 1;

	node.Shape = Res->GetShapeHandle("MAN_A");
	node.Frame = 0;
	node.NodeType = nodeObject;


	Phase = 0;
	MaxPhase = 20;
	Dir = 0;
	MaxDir = 63;

	Insert();
}

void Object::Remove()
{
	if(node.Prev)
		node.Prev->Next = node.Next;
	else
		World->MapDrawHead = node.Next;

	if(node.Next)
		node.Next->Prev = node.Prev;
	else
		World->MapDrawTail = node.Prev;

	node.Prev = node.Next = 0;

	if(--Yptr->RefCnt == 0)
	{
		if(Yptr->Prev)
			Yptr->Prev->Next = Yptr->Next;
		else
			World->YPointersHead = Yptr->Next;

		if(Yptr->Next)
			Yptr->Next->Prev = Yptr->Prev;
		else
			World->YPointersTail = Yptr->Prev;
	}

}


void Object::Insert()
{

	Yptr = World->UpdateYPointers(&node);
	World->InsertNode(&node, Yptr->Node);
}


//BOOL	Object::IsTargetValid(WPoint twp)
//{

//}


// UNDEBUGED! 
// UNCOMPLETED!
void Object::SwitchAnim()
{

	//Prof->mark("SwitchAnim", AnimFrame);
	if(AnimCountUp)
	{
		AnimFrame = 0;
		AnimPhysFrame = AnimSTab->From;
	}
	else
	{
		AnimFrame = (AnimSTab->From - AnimSTab->To) * (AnimSTab->Speed);
		AnimPhysFrame = AnimSTab->From;
	}

	UINT ee = (UINT) AnimSTab->Events[0].Mask;
	for(UINT e = 1; e <= ee; e++)
	{
		if (PendingCmd & AnimSTab->Events[e].Mask ||
			AnimSTab->Events[e].Mask == objcmdNone)
		{
			AnimSTab = AnimSTab->Events[e].STab;
			if(AnimSTab->From == 0)
			{
				AnimSTab->From = Res->GetShapeHandle(AnimSTab->FromName);
				AnimSTab->To = Res->GetShapeHandle(AnimSTab->ToName);
			}
			if(AnimSTab->From > AnimSTab->To)
			{
				AnimCountUp = FALSE;
				AnimFrame = (AnimSTab->From - AnimSTab->To) * (AnimSTab->Speed);
				AnimPhysFrame = AnimSTab->From;
			}
			else
			{
				AnimCountUp = TRUE;
				AnimFrame = 0;
				AnimPhysFrame = AnimSTab->From;
			}
			if (PendingCmd & AnimSTab->Events[e].Mask)
				PendingCmd = objcmdNone;
			break;
		}
	}
}



/*---------------------------------------------------------------------------*/
/*                                                  Created: 08-MAY-95 15:26 */
/* handleEvent                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
void Object::handleEvent( Event& event )
{
	if( event.what == evVsync )
	{
		if(AnimCountUp)
		{
			//Prof->mark("AnimCountUp",event.vsync.skipped);
			AnimFrame += event.vsync.skipped;
			AnimPhysFrame = AnimSTab->From + AnimFrame / AnimSTab->Speed;
			if(AnimPhysFrame > AnimSTab->To)
				SwitchAnim();

			//Prof->mark("AnimFrame, PhysFrame",AnimFrame, AnimPhysFrame);
			Redraw();
			node.Shape = AnimPhysFrame;
			Redraw();
		}
		else
		{
			//Prof->mark("AnimCountDown",event.vsync.skipped);
			AnimFrame -= event.vsync.skipped;
			AnimPhysFrame = AnimSTab->To + AnimFrame / AnimSTab->Speed;
			if(AnimFrame < 0)
				SwitchAnim();

			//Prof->mark("AnimFrame, PhysFrame",AnimFrame, AnimPhysFrame);
			Redraw();
			node.Shape = AnimPhysFrame;
			Redraw();
		}

	}

	if( event.what == evCommand && event.message.command==cmNpcCtrl )
	{
		PendingCmd = event.message.infoInt;


		if (event.message.infoInt & objcmdLeft)
		{
			Redraw();
			//Remove();

			Dir--;
			if(Dir < 0)
			Dir = MaxDir;
			int Frames = (UINT) Res->GetShape(node.Shape)[0];
			node.Frame = (Dir * (Frames-1)) / MaxDir;
			int FDir   = (node.Frame * MaxDir) / Frames;

			//Insert();
			Redraw();
		}

		if (event.message.infoInt & objcmdRight)
		{
			Redraw();
			//Remove();

			Dir++;
			if(Dir > MaxDir)
				Dir = 0;
			int Frames = (UINT) Res->GetShape(node.Shape)[0];
			node.Frame = (Dir * (Frames-1)) / MaxDir;
			int FDir   = (node.Frame * MaxDir) / Frames;

			//Insert();
			Redraw();
		}

		if (event.message.infoInt & objcmdForward)
		{
/*
			Redraw();
			Remove();
			int Frames = (UINT) Res->GetShape(node.Shape)[0];
			node.Frame = (Dir * (Frames-1)) / MaxDir;
			int FDir   = (node.Frame * MaxDir) / Frames;

			LongX += XDirVectors[FDir];
			LongY += YDirVectors[FDir];

			node.wp.x = LongX/128/32;
			node.wp.y = LongY/128/32;

			Phase++;
			if(Phase > MaxPhase)
				Phase = 0;
			int Phases = LastPhase - FirstPhase;
			node.Shape = ((Phase * Phases) / MaxPhase) + FirstPhase;
			Insert();
			Redraw();
*/
		}

		if (event.message.infoInt & objcmdBackward)
		{
/*
			Redraw();
			Remove();
			int Frames = (UINT) Res->GetShape(node.Shape)[0];
			node.Frame = (Dir * (Frames-1)) / MaxDir;
			int FDir   = (node.Frame * MaxDir) / Frames;

			LongX -= XDirVectors[FDir];
			LongY -= YDirVectors[FDir];

			node.wp.x = LongX/128/32;
			node.wp.y = LongY/128/32;

			Phase--;
			if(Phase < 0)
				Phase = MaxPhase;
			int Phases = LastPhase - FirstPhase;
			node.Shape = ((Phase * Phases) / MaxPhase) + FirstPhase;
			Insert();
			Redraw();
*/
		}
	}
}

void Object::Redraw()
{
	SPoint msp;
	BITMAP *bmp;

	bmp = Res->GetShape(node.Shape)[node.Frame+1];
	World->WorldToScreen(node.wp,msp);



	World->ChangedBounds->Push(Bound( msp.x + bmp->xoffset,
 							   		  msp.x + bmp->xoffset + bmp->xsize,
								      msp.y + bmp->yoffset,
								      msp.y + bmp->yoffset + bmp->ysize
								 	)
						   	  );

}


