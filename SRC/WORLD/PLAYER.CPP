#include "tb.h"



ObjPlayer::ObjPlayer()
{

	//Object::Object();

	SeqTabStandStill.FromName 	= "MAN_A";		//Don't redraw THIS!
	SeqTabStandStill.ToName 	= "MAN_A";
	SeqTabStandStill.From		= 0;
	SeqTabStandStill.Speed		= 2;
	SeqTabStandStill.Events		= &EvTabStandStill[0];
	EvTabStandStill[0].Mask 	= 1;
	EvTabStandStill[1].Mask 	= objcmdDrawWpn;
	EvTabStandStill[1].STab 	= &SeqTabDraw;
	EvTabStandStill[2].Mask 	= objcmdForward;
	EvTabStandStill[2].STab 	= &SeqTabSRStep;


	SeqTabDraw.FromName			= "MANDRAW_A";
	SeqTabDraw.ToName 			= "MANDRAW_E";
	SeqTabDraw.From				= 0;
	SeqTabDraw.Speed			= 4;
	SeqTabDraw.Events			= &EvTabDraw[0];
	EvTabDraw[0].Mask 			= 1;
	EvTabDraw[1].Mask 			= objcmdNone;
	EvTabDraw[1].STab 			= &SeqTabStandDraw;

	SeqTabStandDraw.FromName	= "MANDRAW_F";
	SeqTabStandDraw.ToName		= "MANDRAW_F";
	SeqTabStandDraw.From		= 0;
	SeqTabStandDraw.Speed		= 2;
	SeqTabStandDraw.Events		= &EvTabStandDraw[0];
	EvTabStandDraw[0].Mask 		= 1;
	EvTabStandDraw[1].Mask 		= objcmdDrawWpn;
	EvTabStandDraw[1].STab 		= &SeqTabUnDraw;

	SeqTabUnDraw.FromName		= "MANDRAW_E";
	SeqTabUnDraw.ToName			= "MANDRAW_A";
	SeqTabUnDraw.From			= 0;
	SeqTabUnDraw.Speed			= 4;
	SeqTabUnDraw.Events			= &EvTabUnDraw[0];
	EvTabUnDraw[0].Mask 		= 1;
	EvTabUnDraw[1].Mask 		= objcmdNone;
	EvTabUnDraw[1].STab 		= &SeqTabStandStill;

	SeqTabSRStep.FromName		= "MAN_B";
	SeqTabSRStep.ToName			= "MAN_E";
	SeqTabSRStep.From			= 0;
	SeqTabSRStep.Speed			= 4;
	SeqTabSRStep.Events			= &EvTabSRStep[0];
	EvTabSRStep[0].Mask 		= 1;
	EvTabSRStep[1].Mask 		= objcmdNone;
	EvTabSRStep[1].STab 		= &SeqTabRSStep;

	SeqTabRSStep.FromName		= "MAN_E";
	SeqTabRSStep.ToName			= "MAN_B";
	SeqTabRSStep.From			= 0;
	SeqTabRSStep.Speed			= 4;
	SeqTabRSStep.Events			= &EvTabRSStep[0];
	EvTabRSStep[0].Mask 		= 1;
	EvTabRSStep[1].Mask 		= objcmdNone;
	EvTabRSStep[1].STab 		= &SeqTabStandStill;


	AnimSTab = &SeqTabStandStill;
	AnimFrame = 0;
	AnimCountUp = TRUE;

	AnimSTab->From = Res->GetShapeHandle(AnimSTab->FromName);
	AnimSTab->To = Res->GetShapeHandle(AnimSTab->ToName);
}



/*
AnimEvTab::AnimEvTab(int inMask, AnimSeqTab *inSTab)
{
	UINT pos = Mask

AnimSeqTab::AnimSeqTab(
*/
