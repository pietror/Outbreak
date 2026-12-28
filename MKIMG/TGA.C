/////////////////////////////////////////////////
//                                             //
//   TGA.C                                     //
//   (c)1995 by PietroArts                     //
//   TGA image Handling                        //
//                                             //
/////////////////////////////////////////////////

#include "mkimg.h"

WORD	TgaRHeader[9], TgaWHeader[9];
FILE 	*TgaRFile, *TgaWFile;
int		RTgaXsize, RTgaYsize;
int		WTgaXsize, WTgaYsize;
char	*RTgaImg, *WTgaImg;
char	pal[768];

void GetTga(char *name)
{
	int	imgsize;

	TgaRFile = FopenRb(name);
	fread(TgaRHeader,1,18,TgaRFile);		//read header
	RTgaXsize=TgaRHeader[6];
	RTgaYsize=TgaRHeader[7];
	if(TgaRHeader[8]!=0x18 || TgaRHeader[1]!=2)
		Error(ERR_TGAFOR,name);

	imgsize = RTgaXsize * RTgaYsize *3;
	RTgaImg = GetMem(imgsize);
	fread(RTgaImg, imgsize, 1, TgaRFile);
	fclose(TgaRFile);
}

void GetTgaHeader(char *name)
{
	TgaRFile = FopenRb(name);
	fread(TgaRHeader,1,18,TgaRFile);		//read header
	RTgaXsize=TgaRHeader[6];
	RTgaYsize=TgaRHeader[7];
	if(TgaRHeader[8]!=0x18 || TgaRHeader[1]!=2)
		Error(ERR_TGAFOR,name);
	fclose(TgaRFile);
}



void OpenWTga(char *name, int Xsize, int Ysize)
{
	TgaWFile = FopenWb(name);

	memset(TgaWHeader, 0, 18);		//clear header
	TgaWHeader[1] = 2;				//uncompressed
	TgaWHeader[6] = WTgaXsize = Xsize;
	TgaWHeader[7] = WTgaYsize = Ysize;
	TgaWHeader[8] = 0x18;			//24bit

	fwrite(TgaWHeader,1,18,TgaWFile);
	WTgaImg = GetMem(Xsize * Ysize *3);
	memset(WTgaImg, 255, Xsize * Ysize *3);		//clear buffer
}

void CloseWTga(void)
{
	fwrite(WTgaImg, WTgaXsize * WTgaYsize * 3, 1, TgaWFile);
	FreeMem(WTgaImg);
	fclose(TgaWFile);
}


void InsertTga(int xpos, int ypos)
{

	int y, ry, rpos, wpos;

	ry=0;

	for( y=ypos; y < ypos+RTgaYsize; y++)
	{
		wpos= y * WTgaXsize * 3 + (xpos*3);
		rpos= ry * RTgaXsize * 3;

		ry++;
		memcpy(WTgaImg+wpos, RTgaImg+rpos, RTgaXsize * 3);
	}
	FreeMem(RTgaImg);
}

void GetTga256(char *name)
{
	int	imgsize, ycnt, tr, tg, tb;

	TgaRFile = FopenRb(name);
	fread(TgaRHeader,1,18,TgaRFile);		//read header
	RTgaXsize=TgaRHeader[6];
	RTgaYsize=TgaRHeader[7];
	if(TgaRHeader[8]!=8)
		Error(ERR_TGAFOR256,name);

	fread(pal,1,768, TgaRFile);
	for(ycnt=0;ycnt<256;ycnt++)
	{
		tr=*(pal+(ycnt*3)+2);
		tg=*(pal+(ycnt*3)+1);
		tb=*(pal+(ycnt*3));

		*(pal+(ycnt*3)+2)=tb/4;
		*(pal+(ycnt*3)+1)=tg/4;
		*(pal+(ycnt*3))=tr/4;
	}
	imgsize = RTgaXsize * RTgaYsize;
	RTgaImg = GetMem(imgsize);
	fread(RTgaImg, imgsize, 1, TgaRFile);
	fclose(TgaRFile);
}

void CloseRTga(void)
{
	fclose(TgaRFile);
}

void SavePal(char *fname)
{
	FILE *palhandle;

	palhandle=FopenWb(fname);
	fwrite(pal,1,768,palhandle);
	fclose(palhandle);
}

void SaveImg(char *fname, int xpos, int ypos, int xsize, int ysize)
{
	FILE 	*imgfile;
	int 	y, ry=0, rpos, wpos, outx, ycnt, fromo, too;
	char 	*outimg;

	imgfile=FopenWb(fname);

	if((xsize%4)!=0)
		outx=xsize+(abs(4-(xsize%4)));
	else
		outx=xsize;

	fwrite(&outx,1,2,imgfile);
	fwrite(&ysize,1,2,imgfile);
	outimg=GetMem(outx*ysize);
	memset(outimg,0,outx*ysize);

	for(ycnt=ysize;ycnt>0;ycnt--)
	{
		fromo=ypos * RTgaXsize + xpos;
		too=(ycnt-1) * outx;
		memcpy(outimg+too,RTgaImg+fromo,xsize);

		ypos++;
	}
	fwrite(outimg,1,outx*ysize,imgfile);
	fclose(imgfile);
	free(outimg);
}


void FilterColors256(int Treshold)
{
	int	o;

	for(o=0; o < RTgaXsize * RTgaYsize; o++)
	{
		if(RTgaImg[o]==1)
			RTgaImg[o]=0;
	}
}

void FilterColors24b(int Treshold)
{
	int	o;

	for(o=0; o < RTgaXsize * RTgaYsize *3; o+=3)
	{
		if(RTgaImg[o] + RTgaImg[o+1] + RTgaImg[o+2] < Treshold)
			RTgaImg[o] = RTgaImg[o+1] = RTgaImg[o+2] = 0;
	}
}

