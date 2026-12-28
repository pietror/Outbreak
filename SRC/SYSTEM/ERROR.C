/////////////////////////////////////////////////
//                                             //
//   ERROR.C                                   //
//   (c)1995 by PietroArts                     //
//   Fatal Error Handling                      //
//                                             //
/////////////////////////////////////////////////

#include "tb.h"

FILE *Flog=NULL;


static char *fatalErrorsStr[__LastfatalError+1] =
{
	"Program halted by code",							//errEnd
	"Bound Stack Overflow",								//errBSOverflow
	"Bound Stack Underflow",							//errBSUnderflow

	"",													//errFile
	"Can't read from resource file",					//errResRFile
	"Can't open from resource file",					//errResOFile

	"Not Enough Low Memory",							//errLoMem
	"Not Enough High Memory",							//errHiMem
	"",													//errMinHiMem

	"This program requires VESA VBE 1.2+",				//errNoVesa
	"Can't initialize VESA video mode",					//errVesaMode

	"Syntax Error",										//errSyntax
	"Bad Frame number (of Shape)",						//errBadFrameNo,
	"Using Uninitialized Profiler",						//errProfNotInit

	"Bad WorldMap Head",
	"Bad WorldMap Tail",
	"Bad WorldMap Node Link",

	"Error in Error reporting!"		//ALWAYS LAST!!!!!
};

//for up-calls from assembler... (HACK!)
void _Error(int errval)
{
	Error(errval, -1, "*.asm");
}

void Error(int errval, int line, char *file,...)
{
	va_list ap;
	char	*msg, *opt=NULL;

	//catch nonexistant errval's
	if(errval > __LastfatalError+1)
		errval = __LastfatalError+1;

	restoreMode();
	msg = fatalErrorsStr[errval];
	if(errval == errMinHiMem)
	{
		UINT size;
		va_start(ap, file);
		size=va_arg(ap, UINT);
		va_end(ap);
		fprintf(stderr, "I Need %u kb more of High Memory to run\n",size/1024);
		fcloseall();
		exit(errval);
	}
	if(errval >= errFile && errval <= errResOFile || errval==errProfNotInit
		|| errval == errEnd)
	{
		if(errval==errFile)
			msg = sys_errlist[errno];
		//only one optional argument!
		va_start(ap, file);
		opt=va_arg(ap, char *);
		va_end(ap);
	}

	fprintf(stderr, "\nFatal Error in %s at line %i\n", file, line);
	if (opt) fprintf(stderr, "%s: ",opt);
	fprintf(stderr, "%s\n", msg);

	//RemoveKeyboard();
	//fcloseall();
	fprintf(stderr, "Mayday! Mayday! I'm going down!!\n\n");
	doExit();
}

/*
void PrintError(char *txt)
{
	if(Flog!=NULL)
	{
		fprintf(Flog, txt);
		fflush(Flog);
	}
	else
	{
		Flog=fopen("e:\\watcom\\debug\\task\\tbird.log","at");
		fprintf(Flog, "\n\n-----------------------------------------------------------------------------\n\n");
		fflush(Flog);
	}
}


void FortifyInit(void)
{
#ifdef FORTIFY
	Fortify_SetOutputFunc(PrintError);
#endif
}

void Quit()
{
	restoreMode();
	fcloseall();
}

void LogIt(char *str,...)
{
	va_list ap;
	char	buf[255];

	//if(Logging)
	{
		va_start(ap,str);
		vsprintf(buf,str,ap);
		PrintError(buf);
		va_end(ap);
	}
}

*/
