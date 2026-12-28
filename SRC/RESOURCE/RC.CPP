//////////////////////////////////////
//                   18-APR-95 22:38//
//                                  //
// RESOURCE COMPILER                //
// (c) Copyright 1995 PietroArts    //
//                                  //
//////////////////////////////////////


#define CREATERES 1

#include "tb.h"

#define SLEN 120
#define WORKBUFSIZE 1024 * 1024		//1mb
#define WORKBUFCOUNT 100



#define ShapeXsize(a) (((short *)a)[0])
#define ShapeYsize(a) (((short *)a)[1])
#define ShapeXoffset(a) (((short *)a)[2])
#define ShapeYoffset(a) (((short *)a)[3])




// Dummy restore Mode, when compiling RC.CPP with ERROR.C
void 	restoreMode(void) { };


class token
{
	UINT	LineNumber;
	FILE	*INIstream;

public:

	token(char *fname);
	~token() { fclose(INIstream); };
	end()	 { return feof(INIstream); };


	char towhite(char c);
	rmspace();
	Comment_Killer();
	char CheckSeparator();
	char GetSeparator();
	int GetInt();
	void GetLine(char s[]);
	GetToken(char s[]);
};

token::token(char *fname)
{

	if(NULL==(INIstream = fopen(fname,"rt")))
	{
		Error(errFile, EMARK, fname);
	}
	LineNumber=1;
}


//
// Transforms all white spaces to blanks

char token::towhite(char c)
{
  if (c=='\n') LineNumber++;

  if 	(
  		  (c=='\n')
  		||(c=='\t')
		  )
	     return(' ');

  return(c);
}

//
// Removes blank space before next token

token::rmspace()
{
  char c;
  while (((c=towhite(fgetc(INIstream)))==' ') && !feof(INIstream));
  ungetc(c,INIstream);
}

//
// Comment Killer

token::Comment_Killer()
{
  char c;

  c='\0';
  while (c != '\n' && !feof(INIstream))
  {
    c = fgetc(INIstream);
  }
  LineNumber++;
}


//

char token::CheckSeparator()
{
	char	c;

	rmspace();
	c=fgetc(INIstream);
	ungetc(c,INIstream);
	return(c);
}


char token::GetSeparator()
{
	char str[SLEN];

	GetToken(str);

	if 	(
  		  (*str==',')
		||(*str=='+')
		||(*str=='=')
		  )
		return(*str);

	return('\0');

}

//

int token::GetInt()
{
	char str[SLEN];
	int val;

	GetToken(str);

	val=atoi(str);
	if(val==0 && *str!='0')
		Error(errSyntax, EMARK);
/*
	if(val<-65535||val>65535)
		Error(ERR_RANGE,str);
*/
  return(val);
}

void token::GetLine(char s[])
{
	char	c;
	int		x=0;

	while (!feof(INIstream) && x<(SLEN-1))
	{
		s[x++]=c=fgetc(INIstream);
		if (c=='\n')
		{
			s[--x]='\0';
			break;
		}
	}
}


//
// Get next token from stdin

token::GetToken(char s[])
{
	char c;
	int x;

	x=0; s[0]=c='\0';

	rmspace();

	while (!feof(INIstream) && x<(SLEN-1))
	{
		s[x++]=c=toupper(towhite(fgetc(INIstream)));
		if (c==' ')
		{
			s[--x]='\0';
			break;
		}
		if (c=='='||c==','||c=='+')
		{
			if(x==1)
			{
				s[x]='\0';				//return only at start of token
				break;

			}
			else
			{
				s[--x]='\0';			//use as stop char
  				ungetc(c,INIstream);
				break;
			}
		}
		if (c=='#'|| c==';')
		{
			x--;
			Comment_Killer();
			rmspace();
		}
	}
}


void makename(char *path, char *fname, char *ext)
{
	char buf[100];

	if(*path!='\0')
	{
		if(*fname!='\\')
		{
			strcpy(buf,path);
			if(path[strlen(path)-1]!='\\')
				strcat(buf,"\\");
		}
	}
	strcat(buf,fname);
	if(*ext!='0')
	{
		if(NULL==strstr(fname,"."))
		{
			if(*ext!='.')
				strcat(buf,".");
			strcat(buf,ext);
		}
	}
	strcpy(fname,buf);
}


enum KeyNums
{
	kwNotFound = -1,

	kwPath,
	kwExt,

	kwShape,
	kwDontCache,

	kwFrame,
	kwOffset,

	kwStore,

	kwBound,

	__LastKeyWord
};

static char *KeyWords[__LastKeyWord] =
{
	"PATH",
	"EXT",

	"SHAPE",
	"DONTCACHE",

	"FRAME",
	"OFFSET",

	"STORE",

	"BOUND",

};


int isKeyWord(char *key)
{
	for(int i=0; i < __LastKeyWord; i++)
	{
		if(strlen(key) < strlen(KeyWords[i]))
			continue;

		if(strcmpi(key, KeyWords[i]) == 0)
			return(i);
	}
	return(kwNotFound);
}


//

/*
struct TypeFlagEntry
{
	int	xsize, ysize, zsize;
};
*/

TypeFlagEntry TypeFlags[1024];


Resource *res;


int		ShapeNum = -1, FrameNum, cSection;
char*		ShapeName=NULL, *FrameName=NULL;
char*		data=NULL;
char		path[60]="\0", ext[14]="\0";

int		foX=0, foY=0, soX=0, soY=0, useF;			//offsets

UINT		sizes[WORKBUFCOUNT];
SHAPE*		Shape;
SHAPE*		ShpBuf;
int		datasize=0;

int		BoundX, BoundY, BoundZ, BoundUsed=FALSE;

//

int Store(char *fname)
{
	FILE	*fi;
	char	fn[120];
	int		fsize;

	strcpy(fn, fname);
	makename(path, fn, ext);

	if((fi=fopen(fn,"rb"))==NULL)
		Error(errFile, EMARK, fn);

	fseek(fi, 0, SEEK_END);
	fsize=ftell(fi);
	rewind(fi);

	if(NULL==(data=(char *) malloc(fsize)))
		Error(errHiMem, EMARK);
	fread(data, 1, fsize, fi);
	fclose(fi);
	res->PutMem(data, fsize, fname, resTypeRaw);
	free(data);

	return(TRUE);
}

//

//put frame bitmap to temporary storage (ShpBuf[framenum])
PutBitmap(BITMAP* bmp)
{
	register char *tmp;

	tmp = (char *) ShpBuf[0];
	tmp++;
	ShpBuf[0]=(BITMAP *) tmp;

	ShpBuf[(UINT)ShpBuf[0]] = bmp;
}


//Frame Definition Terminated - save it.
//
int EndFrame()
{
	char	fname[120];
	FILE	*fi;
	int		fsize;

	if(FrameName == NULL)
		return(FALSE);

	strcpy(fname, FrameName);
	makename(path, fname, ext);

	if((fi=fopen(fname,"rb"))==NULL)
		Error(errFile, EMARK, fname);

	fseek(fi, 0, SEEK_END);
	fsize=ftell(fi);
	rewind(fi);

	short xsize, ysize;

	fread(&xsize,1,sizeof(short),fi);
	fread(&ysize,1,sizeof(short),fi);

	if(NULL==(data=(char *) malloc(xsize*ysize+SHAPEHDRSIZE)))
		Error(errHiMem, EMARK);

	ShapeXsize(data) = xsize;
	ShapeYsize(data) = ysize;
	ShapeXoffset(data) = useF ? foX : soX;
	ShapeYoffset(data) = useF ? foY : soY;

	fread(data+SHAPEHDRSIZE, 1, xsize * ysize, fi);
	fclose(fi);

	//put frame bitmap to temporary storage (ShpBuf[framenum])
	PutBitmap( (BITMAP*) data);

	sizes[(UINT)ShpBuf[0]] = xsize*ysize+SHAPEHDRSIZE;

	//total datasize stored for this shape (all frames)
	datasize+=xsize * ysize + SHAPEHDRSIZE;

	free(FrameName);
	FrameName=NULL;			//indicate 'nothing in frame buffer'
	return(TRUE);
}

int EndShape()
{
	EndFrame();

	UINT cnt = (UINT) ShpBuf[0], ssize;

	if(ShapeName == NULL)
		return(FALSE);

	ssize = (sizeof(SHAPE)*(cnt+1))+datasize;
	Shape = (SHAPE*) new char[ssize];

	Shape[0] = ShpBuf[0];				//new count

	if(BoundUsed)
	{
		TypeFlags[ShapeNum].xsize = BoundX;
		TypeFlags[ShapeNum].ysize = BoundY;
		TypeFlags[ShapeNum].zsize = BoundZ;
	}
	else
		TypeFlags[ShapeNum].xsize =
		TypeFlags[ShapeNum].ysize =
		TypeFlags[ShapeNum].zsize = 0;


	char *dbas= (char *)Shape;
	UINT dpos = ((UINT )ShpBuf[0]+1)*sizeof(BITMAP*);

	for(UINT i=1; i<=cnt; i++)
	{
		register char *tmp;

		memcpy(dbas+dpos, ShpBuf[i], sizes[i]);

		//Shape[i] = (BITMAP *) sizes[i];			//for RF not pointer but size
		Shape[i] = (BITMAP *) (dpos);
		dpos+=sizes[i];
	}

	printf("SHAPE %s (#%u, %u frames)\n", ShapeName, ShapeNum, Shape[0]);
	res->PutMem(dbas, ssize, ShapeName, resTypeShape);

	delete Shape;			//release tmp shape


	free(ShapeName);
	ShapeName=NULL;			//indicate 'nothing in shape buffer'

	datasize=0;
	ShpBuf[0]=0;

	return TRUE;
}


SaveTypeFlags()
{
	printf("Saving TypeFlags[%i]\n",ShapeNum);
	//TypeFlags[0].xsize = ShapeNum;
	res->PutMem((char *) &TypeFlags, ShapeNum * sizeof(TypeFlagEntry), "TypeFlags", resTypeRaw);
}


//
int CompileResource(char *fname)
{
	char	str[SLEN];
	int		k;

	ShpBuf = new SHAPE[WORKBUFCOUNT];	//alloc workbuffer
	ShpBuf[0] = 0;



	token in(fname);
	printf("\n");

	if (in.end()) return(0);
	while (!in.end())
	{
    	in.GetToken(str);
		if(str[0]==0xff && str[1]==0xff)			//got EOF?
			break;
		k = isKeyWord(str);
		switch (k)
		{
			case kwPath:		EndShape();in.GetToken(path); break;
			case kwExt:			EndShape();in.GetToken(ext); break;

			case kwStore:		in.GetToken(str); Store(str); break;
			case kwShape:
								EndShape();				//end of prev SHAPE def
								in.GetToken(str);
								ShapeName=strdup(str);
								ShapeNum++;
								FrameNum=0;
								cSection=kwShape;
								BoundUsed=FALSE;
								soX=soY=0;				//shape offset override
								break;
			case kwBound:
								BoundX=in.GetInt();
								BoundY=in.GetInt();
								BoundZ=in.GetInt();
								BoundUsed=TRUE;
								break;

			case kwFrame:
								EndFrame();
								in.GetToken(str);
								FrameName=strdup(str);
								FrameNum++;
								cSection=kwFrame;	//currently in FRAME sect.
								useF=FALSE;			//no frame offsets def yet
								break;
			case kwOffset:
								int	ox, oy;
								ox = in.GetInt();
								oy = in.GetInt();
								if(cSection==kwFrame) {	//override for this frame only
									foX = ox;
									foY = oy;
									useF=TRUE; }
								else {
									soX = ox;
									soY = oy; }
								break;
			case kwNotFound:
								//syntax error
								Error(errSyntax, EMARK);
								break;
		}
	}
	EndFrame();
	EndShape();

	SaveTypeFlags();

	delete ShpBuf;					 			//release workbuffer

	printf("\n");

	return(TRUE);
}


main()
{
	res = new Resource("outbreak.prf");
	CompileResource("main.rsf");
	delete res;
}

//dummy
void doExit(void)
{
	exit(-1);
}
