
//main
void doExit(void);

//
char* cdecl GetLowMem(unsigned int Msize, unsigned short *Sel);
void cdecl	FreeLowMem(unsigned int Sel);

int	cdecl Rint386x( int, _REGS *, _REGS *, _SREGS * );




//ERROR
enum fatalErrors
{
	errEnd,

	errBSOverflow=1,					//hardwired for .asm!
	errBSUnderflow=2,					//hardwired for .asm!

	errFile,
	errResRFile,
	errResOFile,

	errLoMem,
	errHiMem,
	errMinHiMem,

	errNoVesa,
	errVesaMode,

	errSyntax,

	errBadFrameNo,
	errProfNotInit,

	errWmapHead,
	errWmapTail,
	errWmapLink,

	__LastfatalError
};

#define EMARK __LINE__, __FILE__
#define LOGFILE "tbird.log"

void _Error(int errval);
void Error(int errval, int line, char *file,...);
void FortifyInit(void);
void LogIt(char *str,...);

//FILE

int	cdecl _dos_seek( int handle, int pos );
int	cdecl _dos_fsize( int handle );
int	cdecl _dos_ftell( int handle );

UINT LargestFreeMem();

//KEYBOARD

extern int ImmediateQuit;
extern char KeyboardMap[];
extern char KbdQueue[];
extern UINT KbdQueueTail;
extern UINT KbdQueueHead;
extern UINT KbdQueueOverflow;

void InstallKeyboard();
void RemoveKeyboard();

