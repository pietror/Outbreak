
//Bunds Stack


#include "tb.h"



BoundStack::BoundStack(int bdepth)
{
	Depth = bdepth;
	Bounds = new Bound[Depth];
	BoundSP = 0;

}


BoundStack::~BoundStack()
{
	delete Bounds;
}


//target stack is cleared, sources are not!
void BoundStack::Join(BoundStack& first, BoundStack& second)
{
	int fsp = first.BoundSP;
	int ssp = second.BoundSP;
	BoundSP = 0;
	for(;;)
	{
		if( !first.Empty() )
			Push( first.Pop() );

		if( !second.Empty() )
			Push( second.Pop() );

		if( first.Empty() && second.Empty() )
			break;
	}
	first.BoundSP = fsp;
	second.BoundSP = ssp;
}



