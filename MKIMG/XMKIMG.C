
#include	"mkimg.h"

int UsedHiMem;

void ChangeExt(char *buf, char *ext)
{
	int		p;
	int		f=0,s;

	s=strlen(buf);

	for(p=s; p >= 0; p--)
	{
		if(buf[p]=='.')
		{
			buf[p]=NULL;
			break;
		}

		if(buf[p]=='\\')
			break;
	}
	strcat(buf, ".");
	strcat(buf, ext);
}



void main(int argc, char *argv[])
{
	char 		fname[80], name[80], dest[80], LineBuf[255];
	int			images=0, xpos=0, ypos=0, nexty=0;
	FILE		*lstfile;

	printf("Copyright (c) PietroArts, 1995\n");
	printf("Image Thumbnail DeComposer\n\n");

	if(argc < 2)
	{
		printf("Syntax: XMKIMG THUMBS8b.TGA\n\n");
		exit(-1);
	}

	if(argc == 3)
		strcpy(dest, argv[2]);
	else
		*dest=NULL;

	strcpy(fname,argv[1]);
	ChangeExt(fname,"tga");

	GetTga256(fname);
	printf("Decomposing from %s (%uX%u), %u bytes\n", fname, RTgaXsize, RTgaYsize, RTgaXsize*RTgaYsize);

	if(*dest!=NULL)
	{
		if(dest[strlen(dest)-1]!='\\')
		{
			dest[strlen(dest)]='\\';
			dest[strlen(dest)+1]=NULL;
		}
		printf("Saving to: %s\n", dest);
	}

	ChangeExt(fname,"lst");
	printf("List file: %s\n\n", fname);
	lstfile = FopenRt(fname);

	FilterColors256(0);
	strcpy(LineBuf, dest);
	strcat(LineBuf, PALNAME);
	SavePal(LineBuf);

	do
	{
		fgets(LineBuf,255,lstfile);
		sscanf(LineBuf,"%s %s %u %u %u %u\n",
 			fname, name, &xpos, &ypos, &WTgaXsize, &WTgaYsize);

		ChangeExt(name, "img");
		strcpy(LineBuf, dest);
		strcat(LineBuf, name);

		printf("%s [%s] (%ux%u) AT: %u,%u\n", name, fname, WTgaXsize, WTgaYsize, xpos, ypos);
		SaveImg(LineBuf, xpos, ypos, WTgaXsize, WTgaYsize);

	} while(!feof(lstfile));

	CloseRTga();
	fclose(lstfile);
}


