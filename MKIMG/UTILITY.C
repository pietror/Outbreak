/////////////////////////////////////////////////
//                                             //
//   UTILITY.C                                 //
//   (c)1994 by PietroArts                     //
//   Memory & Other Utility Functions          //
//                                             //
/////////////////////////////////////////////////

#include "mkimg.h"



_meminfo MemInfo;
int MemPageSize=-1;


void *GetMem(size_t size)
{
	void *tmp;
	char sizestr[20];

	if(NULL==(tmp=malloc(size)))
	{
		ultoa(size,sizestr,10);
		Error(ERR_MEMORY,sizestr);
	}

	UsedHiMem+=size;
	return(tmp);
}

void FreeMem(void *block)
{
	UsedHiMem-=_msize(block);
	if(UsedHiMem<-1000)
		Error(ERR_MEMORYCORR,"FreeMem");
	free(block);
}

char *StrDup(char *str)
{
	char 	*newstr;
	int		strsize=strlen(str)+1;

	newstr=GetMem(strsize);
	memcpy(newstr,str,strsize);
	return(newstr);
}



FILE *FopenRb(char *name)
{
	FILE *tmp;

	if(NULL==(tmp=fopen(name,"rb")))
		Error(ERR_FILE,name);
	rewind(tmp);
	return(tmp);
}

FILE *FopenRt(char *name)
{
	FILE *tmp;

	if(NULL==(tmp=fopen(name,"rt")))
		Error(ERR_FILE,name);
	rewind(tmp);
	return(tmp);
}

FILE *FopenWb(char *name)
{
	FILE *tmp;

	if(NULL==(tmp=fopen(name,"wb")))
		Error(ERR_FILE,name);
	return(tmp);
}

FILE *FopenWbu(char *name)
{
	FILE *tmp;

	if(NULL==(tmp=fopen(name,"wb+")))
		Error(ERR_FILE,name);
	return(tmp);
}


FILE *FopenWt(char *name)
{
	FILE *tmp;

	if(NULL==(tmp=fopen(name,"wt")))
		Error(ERR_FILE,name);
	return(tmp);
}


