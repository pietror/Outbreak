
#include "tb.h"

static	int Profiler::ProfilerInitialized=FALSE;


Profiler::Profiler(char *fName)
{//                                                                                        000:000  00:000:000
	char *formline = "@ME.FORMAT                                                                    \r\n" \
	                 "Class::Funct\tdifftime\t stamp\r\n" \
					 "-------------------------------------------------------------------------------\r\n";
	UINT	writed;

	ProfilerInitialized = TRUE;

	if(_dos_creat(fName, _A_NORMAL, &fHandle) != 0)
		Error(errFile, EMARK, fName);
	_dos_write( fHandle, formline, strlen(formline), &writed );

	timer.Start();
	diff=0;
	mark("Profiler::Profiler()");			//mark also our initialization
}


Profiler::~Profiler()
{
	//Let close it by system - so destructor profiling is possible
	//ProfilerInitialized = FALSE;
	//_dos_close(fHandle);
}

void Profiler::mark(char *text)
{
	UINT	writed;
	char 	buf[160];

	timer.Stop();

	if(!ProfilerInitialized)
		Error(errProfNotInit,EMARK, text);

	accumulated += timer.Get();		//don't count overhead
	diff = accumulated - diff;

	sprintf(buf, "%s\t%03i:%03i\t%02i:%03i:%03i\r\n",
				text,

				(diff/1000) % 1000,			//ms
				(diff) %1000,					//us


				//(accumulated/1000000/60) % 60,	//min
				(accumulated/1000000) % 60,			//sec
				(accumulated/1000) % 1000,			//ms
				(accumulated) %1000					//us
			);

	_dos_write( fHandle, buf, strlen(buf), &writed );
	diff = accumulated;
	timer.Start();
}

void Profiler::skip()
{
	accumulated += timer.Get();		//don't count overhead
	diff = accumulated - diff;
	diff = accumulated;
	timer.Start();
}


void Profiler::mark(char *text, Event& Event)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!

	switch (Event.what)
	{
		case evNothing:
							skip(); return;
							sprintf(pbuf, "%s(evNothing)", text);
							break;
		case evMouseDown:	sprintf(pbuf, "%s(evMouseDown at %i,%i)", text, Event.mouse.where.x, Event.mouse.where.y);
							break;
		case evMouseUp:		sprintf(pbuf, "%s(evMouseUp at %i,%i)", text, Event.mouse.where.x, Event.mouse.where.y);
							break;
		case evMouseMove:	sprintf(pbuf, "%s(evMouseMove to %i,%i)", text, Event.mouse.where.x, Event.mouse.where.y);
							break;
		case evMouseAuto:	sprintf(pbuf, "%s(evMouseAuto at %i,%i)", text, Event.mouse.where.x, Event.mouse.where.y);
							break;
		case evKeyDown:		sprintf(pbuf, "%s(evKeyDown (%u))", text, Event.key.keyCode);
							break;
		case evKeyUp:		sprintf(pbuf, "%s(evKeyUp (%u))", text, Event.key.keyCode);
							break;
		case evCommand:		sprintf(pbuf, "%s(evCommand (%u/%08x))", text, Event.message.command, Event.message.infoLong);
							break;
		case evBroadcast:	sprintf(pbuf, "%s(evBroadcast (%u/%08x))", text, Event.message.command, Event.message.infoLong);
	}

	mark(pbuf);
}

void Profiler::mark(char *text, UINT num)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!
	sprintf(pbuf, "%s %u", text, num);
	mark(pbuf);
}

void Profiler::mark(char *text, UINT num, char *txt1)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!
	sprintf(pbuf, "%s %u (%s)", text, num, txt1);
	mark(pbuf);
}


void Profiler::mark(char *text, int num1, int num2)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!
	sprintf(pbuf, "%s %i,%i", text, num1, num2);
	mark(pbuf);
}

void Profiler::mark(char *text, int num1, int num2, int num3)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!
	sprintf(pbuf, "%s (%i,%i,%i)", text, num1, num2, num3);
	mark(pbuf);
}


void Profiler::mark(char *text, int num1, int num2, int num3, int num4)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!
	sprintf(pbuf, "%s %i,%i,%i,%i", text, num1, num2, num3, num4);
	mark(pbuf);
}


void Profiler::mark(char *text, SPoint point)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!

	sprintf(pbuf, "%s[%i,%i]", text, point.x, point.y);
	mark(pbuf);
}

void Profiler::mark(char *text, WPoint point)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!

	sprintf(pbuf, "%s [%i,%i,%i]", text, point.x, point.y, point.z);
	mark(pbuf);
}


void Profiler::mark(char *text, Bound bound)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!

	sprintf(pbuf, "%s [LB=%i RB=%i TB=%i BB=%i]", text, bound.LB, bound.RB, bound.TB, bound.BB);
	mark(pbuf);
}



void Profiler::mark(char *text, SRect r)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!

	sprintf(pbuf, "%s[%i,%i/%i,%i]", text, r.a.x, r.a.y, r.b.x, r.b.y);
	mark(pbuf);
}

void Profiler::mark(char *text, BOOL yn)
{
	char 	pbuf[80];
	timer.Stop();		//don't count Profiler overhead!

	sprintf(pbuf, "%s[%s]", text, yn?"YES":"NO");
	mark(pbuf);
}

void Profiler::DumpWorldMap()
{
	timer.Stop();		//don't count Profiler overhead!
	char 	pbuf[80];
	MapNode *mn = World->MapDrawHead;

	sprintf(pbuf, "WorldMap Dump ------------------------------");
	mark(pbuf);

	while (mn)
	{
		sprintf(pbuf, "Node: %i,%i,%i", mn->wp.x, mn->wp.y, mn->wp.z);
		mark(pbuf);
		mn = mn->Next;
	}
}
