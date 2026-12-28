
int		ColorTreshold;
int		filtered[COLOR_TRESHOLD_MAX];

char	pal[768];

/***************************************************************************/
/**                                                                        */
/**                 M A I N                                                */
/**                                                                        */
/***************************************************************************/

//COMPOSE v1.0

void main(int argc, char *argv[])
{

	unsigned char	LineBuf[255],image[15],dummy1[50],dummy2[50],*timg,
					*outimg,tr,tg,tb,*trr;

	unsigned int InX,InY,MaxX,TotalY,FilesListed,AtY,TSize,fromo,too,ycnt;

	WORD	TgaHeader[9];

	FILE 	*listhandle,*inhandle,*imghandle;
    struct	find_t  fileinfo;
    unsigned rc;	/* return code */

	printf("\nXCOMPOSE; (c)1994 by PietroArts\n");
	if(argc<2)
	{
		printf("xcompose filename.lst\n"
			   "decompose all listed images from thumbnail\n");
		exit(0);
	}

	ColorTreshold=atoi(argv[2]);
	if(ColorTreshold>COLOR_TRESHOLD_MAX)
	{
		printf("COLOR TRESHOLD too large (%u, max=%u)\n",ColorTreshold,COLOR_TRESHOLD_MAX);
		exit(-1);
	}
	printf("COLOR TRESHOLD =%u\n",ColorTreshold);
	listhandle=fopen(argv[1],"r");
	inhandle=fopen("thumb256.tga","rb");
	rewind(listhandle);

	fgets(LineBuf,255,listhandle);
	sscanf(LineBuf,"%s %s %u %u %u",dummy1,dummy2,&FilesListed,&MaxX,&TotalY);

	if(strnicmp("* LISTED",LineBuf,8)!=NULL)
		if(strnicmp("* SITUATED",LineBuf,10)!=NULL)
		{
			printf("\nUnknown format...\n");
			exit(-1);
		}
		else
			printf("\nDecomposing %u files from thumb256.tga...(%uX%u)\n",FilesListed,
								MaxX,TotalY);
	else
	{
		printf("\nMust be Situated first...\n");
		exit(-1);
	}

	fread(TgaHeader,1,18,inhandle);
	MaxX=TgaHeader[6];
	TotalY=TgaHeader[7];
	if(TgaHeader[8]!=0x08)
	{
		printf("\nMust be uncompressed 256 color TGA file...\n");
		exit(-1);
	}
	TSize=MaxX*TotalY;
	if(NULL==(timg=malloc(TSize)))
	{
		printf("\nNot Enough memory\n");
		exit(-1);
	}

	//palette
	fread(pal,1,768,inhandle);
	for(ycnt=0;ycnt<256;ycnt++)
	{
		tr=*(pal+(ycnt*3)+2);
		tg=*(pal+(ycnt*3)+1);
		tb=*(pal+(ycnt*3));

		*(pal+(ycnt*3)+2)=tb/4;
		*(pal+(ycnt*3)+1)=tg/4;
		*(pal+(ycnt*3))=tr/4;
	}

	imghandle=fopen("game.pal","wb");
	fwrite(pal,1,768,imghandle);
	fclose(imghandle);

	fread(timg,1,TSize,inhandle);

	while( fgets( LineBuf, 255, listhandle ) != NULL )
	{
		sscanf(LineBuf,"%s %u %u %u",image,&InX,&InY,&AtY);

		image[strlen(image)-3]='i';
		image[strlen(image)-2]='m';
		image[strlen(image)-1]='g';

		printf("%s: %uX%u AT:%u ",image,InX,InY,AtY);
		if(NULL==(imghandle=fopen(image,"wb")))
		{
			printf("\n%s: Error opening for write\n",image);
			exit(-1);
		}
		if((InX%4)!=0)
		{
			InX=InX+(abs(4-(InX%4)));
			printf("Adjusting to planar to %u\n",InX);

		}
		else
			printf("\n");

		fwrite(&InX,1,2,imghandle);
		fwrite(&InY,1,2,imghandle);

		if(NULL==(outimg=malloc(InX*InY)))
		{
			printf("\nNot enough memory\n");
			exit(-1);
		}
		printf("Filtering colors: ");
		memset(filtered,0,sizeof(int)*COLOR_TRESHOLD_MAX);
		for(ycnt=InY;ycnt>0;ycnt--)
		{
			fromo=(AtY*MaxX);
			too=(ycnt-1)*InX;
			memcpy(outimg+too,timg+fromo,InX);
			for(trr=outimg+too;trr<outimg+too+InX;trr++)
			{
				if(ColorTreshold==0)
				{
					if(*trr==1)
						*trr=0;
				}
				else
				{
					if(pal[*trr]<ColorTreshold &&
				   	pal[1+*trr] <ColorTreshold &&
				   	pal[2+*trr] <ColorTreshold)
					{
						if(filtered[*trr]==0)
						{
							filtered[*trr]=1;
							printf("%u(%u,%u,%u),",*trr,pal[*trr],pal[1+*trr],pal[2+*trr]);
						}
						*trr=0;
					}
				}
			}
			AtY++;
		}
		printf("\n");
		fwrite(outimg,1,InX*InY,imghandle);
		fclose(imghandle);
		free(outimg);

	}

	free(timg);

	fclose(listhandle);
	fclose(inhandle);
}
