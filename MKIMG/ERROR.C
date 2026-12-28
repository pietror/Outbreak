/////////////////////////////////////////////////
//                                             //
//   ERROR.C                                   //
//   (c)1994 by PietroArts                     //
//   Fatal Error Handling                      //
//                                             //
/////////////////////////////////////////////////

#include "mkimg.h"

void Error(int errval,char *txt)
{

	switch (errval)
	{
		case	ERR_END:	printf("Program halted by code: %s\n",txt);break;
		case	ERR_FILE: 	printf("%s: %s\n",txt,sys_errlist[errno]);break;
		case	ERR_MEMORY:	printf("Not Enough Memory (trying allocate %s bytes)\n",txt);break;
		case	ERR_RANGE:	printf("Number out of range: %s\n",txt);break;
		case	ERR_NOTNUM:	printf("Awaiting number (0-255), got: %s\n",txt);break;
		case	ERR_SYNTAX:	printf("Syntax Error: %s\n",txt);break;
		case	ERR_PLANAR:	printf("Image is not Planar: %s\n",txt);break;
		case	ERR_PROG:	printf("Program error: %s\n",txt);break;
		case	ERR_TGAFOR:	printf("%s is not 24bit TGA image\n",txt);break;
		case	ERR_TGAFOR256:	printf("%s is not 256 indexed color TGA image\n",txt);break;
		case	ERR_MEMORYCORR:	printf("%s: Memory Allocation Corrupted\n");break;


		default:			printf("\nUnknown Error\n");break;
	}

	printf("UsedHiMem=%i\n",UsedHiMem);
	fcloseall();

	printf("Mayday! Mayday! I'm going down!!\n\n");

	exit(errval);

}

void LogIt(char *str,...)
{
	FILE *log;
	va_list ap;

	//if(Logging)
	//{
		if(NULL==(log=fopen(LOGFILE,"a+t")))
			Error(ERR_FILE,LOGFILE);
		va_start(ap,str);
		vfprintf(log,str,ap);
		va_end(ap);
		fclose(log);
	//}
}

