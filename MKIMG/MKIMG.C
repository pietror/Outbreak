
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


int GetYsize(void)
{
    struct		find_t  dfileinfo, fileinfo;
    unsigned 	drc, rc;
	char 		fname[80], sname[80];
	int			images=0, xpos=0, ypos=0, nexty=0;

    drc = _dos_findfirst( "*.*", _A_SUBDIR, &dfileinfo ); 	//search subdirs
    while( drc == 0 )
	{
		if( !(dfileinfo.attrib & ~_A_SUBDIR) &&
			dfileinfo.name[0]!= '.')				//is subdir? (no . ..)
		{
			strcpy(sname,dfileinfo.name);
			strcat(sname,"\\*.tga");

    		rc = _dos_findfirst( sname, _A_NORMAL, &fileinfo );
    		while( rc == 0 )
			{
				strcpy(fname,dfileinfo.name);
				strcat(fname,"\\");
				strcat(fname,fileinfo.name);
				GetTgaHeader(fname);
				images++;
				printf("%s          \r", fname);
				if(OUTXSIZE < RTgaXsize)
					Error(ERR_PROG,"maximal x size reached");

				if(xpos+RTgaXsize > OUTXSIZE)	//right edge clipped
				{
					xpos=0;				//left side
					ypos+=nexty;		//next row
					nexty=0;
				}
				xpos+=RTgaXsize;
				if(nexty < RTgaYsize)
					nexty = RTgaYsize;

    			rc = _dos_findnext( &fileinfo );
			}
		}
    	drc = _dos_findnext( &dfileinfo );
	}
	return(ypos+nexty);
}

void main(int argc, char *argv[])
{
    struct		find_t  dfileinfo, fileinfo;
    unsigned 	drc, rc;
	char 		fname[80], sname[80];
	int			images=0, xpos=0, ypos=0, nexty=0, OutYsize;
	FILE		*lstfile;

	printf("Copyright (c) PietroArts, 1995\n");
	printf("Image Thumbnail Composer\n\n");

	if(argc < 2)
	{
		printf("Syntax: MKIMG THUMBS24.TGA\n\n");
		exit(-1);
	}


	printf("Checking input files (\\*.*\\*.TGA)\n");
	OutYsize=GetYSize();

	strcpy(sname,argv[1]);
	ChangeExt(sname,"tga");
	printf("Creating %s (%uX%u) of %u bytes\n", sname, OUTXSIZE, OutYsize, OUTXSIZE*OutYsize*3+TGAHEADERSIZE);
	OpenWTga(sname, OUTXSIZE, OutYsize);

	ChangeExt(sname,"lst");
	printf("List file: %s\n\n", sname);
	lstfile = FopenWt(sname);

    drc = _dos_findfirst( "*.*", _A_SUBDIR, &dfileinfo ); 	//search subdirs
    while( drc == 0 )
	{
		if( !(dfileinfo.attrib & ~_A_SUBDIR) &&
			dfileinfo.name[0]!= '.')				//is subdir? (no . ..)
		{
			strcpy(sname,dfileinfo.name);
			strcat(sname,"\\*.tga");

    		rc = _dos_findfirst( sname, _A_NORMAL, &fileinfo );
    		while( rc == 0 )
			{
				strcpy(fname,dfileinfo.name);
				strcat(fname,"\\");
				strcat(fname,fileinfo.name);
				GetTga(fname);
				images++;
				printf("%s (%ux%u)\n", fname, RTgaXsize, RTgaYsize);
				if(OUTXSIZE < RTgaXsize)
					Error(ERR_PROG,"maximal x size reached");

				if(xpos+RTgaXsize > OUTXSIZE)	//right edge clipped
				{
					xpos=0;				//left side
					ypos+=nexty;		//next row
					nexty=0;
					if(OutYsize < ypos)
						Error(ERR_PROG,"maximal y size reached");
				}
				fprintf(lstfile,"%s %s %u %u %u %u\n",
					fname, fileinfo.name, xpos, ypos, RTgaXsize, RTgaYsize);
				InsertTga(xpos, ypos);
				xpos+=RTgaXsize;
				if(nexty < RTgaYsize)
					nexty = RTgaYsize;


    			rc = _dos_findnext( &fileinfo );
			}
		}
    	drc = _dos_findnext( &dfileinfo );
	}

	printf("\nWriting %u images, %u bytes\n", images, OUTXSIZE*OutYsize*3);
	FilterColors24b(16);
	CloseWTga();
	fclose(lstfile);
}



