
#include "tb.h"


char 		**Palette;			//active palette
int		Gamma = 1;
Resource	*Res;
WorldMap	*World;
Profiler	*Prof;


void SetupMemory()
{
	char 	*tmpmem=NULL;
	UINT	maxmem = LargestFreeMem();

	if(maxmem < MINHIMEM)
		maxmem = MINHIMEM;
	for(UINT i = maxmem; i >= MEMORY_PAGE_SIZE; i-= MEMORY_PAGE_SIZE)
		if(tmpmem=(char *)malloc(i))
			break;
	if(tmpmem) free(tmpmem);
	if((maxmem=_memavl()) < MINHIMEM)
		Error(errMinHiMem, EMARK, MINHIMEM-maxmem);
	//printf("Free HiMem: %01u.%01u Mb\n", maxmem/1024/1024, maxmem/1024);
}


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 27-APR-95 22:16 */
/* initScreen                                                                */
/*                                              Last Change: 28-APR-95 21:26 */
/*---------------------------------------------------------------------------*/
void initScreen()
{
	if(!initSuperVGA())
		Error(errNoVesa, EMARK);
	if(!setSuperVGAMode(0x100))
		Error(errVesaMode, EMARK);

	PageFlip();
	cls(0);
	PageFlip();
	cls(0);

	InitVsyncClock();
	PageFlip();
	PageFlip();
}

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 28-APR-95 21:27 */
/* removeScreen                                                              */
/*                                              Last Change: 28-APR-95 21:27 */
/*---------------------------------------------------------------------------*/
void removeScreen()
{
	restoreMode();
	exitSuperVGA();			//deallocate memory buffers
}


void main(int argc, char *argv[])
{
	SetupMemory();

	//Prof = new Profiler("e:\\watcom\\debug\\task\\outbreak.log");
	Prof = new Profiler("outbreak.log");
	Res = new Resource("outbreak.prf");
	World = new WorldMap;
	InstallKeyboard();
	initScreen();

	Prof->mark("Loading GAMEPAL");
	Palette = (char **) new char[3*sizeof(char*)];
	Palette[0] = (char *) 2;
	Palette[1] = (char *) Res->Get("GAMEPAL");
	//Palette[2] = (char *) Res->Get("GAMEPAL1");
	SetPal(Palette[Gamma], 0, 255, TRUE);
	Prof->mark("Loading MOUSE");
	mouse.setShape(Res->GetShape(Res->GetShapeHandle("MOUSE")));

	Prof->mark("Executing World");
	World->execute();

	doExit();
}

extern "C" {
void PrintCopyright();
}

void doExit(void)
{

	delete Palette;
	removeScreen();
	RemoveKeyboard();
	delete World;
	delete Res;
	delete Prof;

	printf("That was:\n");
	PrintCopyright();
	printf("Have a nice dos...\n");
	exit(0);

}
