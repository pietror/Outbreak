
#include "tb.h"

//---------------------------- Global Variables ---------------------------

#define MAXMODES    50              // Maximum modes available in list

UINT    maxx,maxy,memory;
UINT    maxpage,bytesperline,bytesperpixel;
UCHAR   twobanks = FALSE;
UCHAR   OEMString[80];
USHORT  *modeList;

int		oldMode = -1;              // Old video mode number

UINT	InGraphics = FALSE;

UCHAR   old50Lines;                 // Was old mode 80x50?
UCHAR    curBank;                    // Current read/write bank
UCHAR    bankShift;                 	// Bank granularity adjust factor
UINT    pagesize;                   // Page size for current mode
void    *writeBank = NULL;			// Pointer to write bank routine
void    *readBank =  NULL;			// Pointer to read bank routine

USHORT	VESABufSel = 0;				// Selector for VESABuf (1k size)
UCHAR	*VESABuf;					// FLAT addr  VESABuf (1k size)
UINT	VESABufSeg;					// Real mode segment of VESABuf (ofs=0)

extern	UCHAR font8x16[];			// Bitmap font definition

/*----------------------------- Implementation ----------------------------*/

/* Declare all video mode dependent routines */

void cdecl cls(int color);
void cdecl putPixel(int x,int y,int color);
void cdecl line(int x1,int y1,int x2,int y2,int color);
//void cdecl _EMU_line(int x1,int y1,int x2,int y2,int color);


void CallVBE(union REGS *regs, void *buffer, int size)
/****************************************************************************
*
* Function:		CallVBE
* Parameters:	regs	- Registers to load when calling VBE
*				buffer	- Buffer to copy VBE info block to
*				size	- Size of buffer to fill
*
* Description:	Calls the VESA VBE and passes in a buffer for the VBE to
*				store information in, which is then copied into the users
*				buffers space. This works in protected mode as the buffer
*				passed to the VESA VBE is allocated in conventional
*				memory, and is then copied into the users memory block.
*
****************************************************************************/
{
	struct SREGS	sregs;

	sregs.es = VESABufSeg;
	regs->x.edi = 0;						// ES:DI = buffer
	Rint386x(0x10, regs, regs, &sregs);
	memcpy(buffer, VESABuf, size);
}


void exitSuperVGA(void)
/****************************************************************************
*
* Function:		exitSuperVGA
*
* Description:	Cleans up after using the SuperVGA library. We need to
*				de-allocate any real mode memory that we have allocated
*				during the operation of the library, and any protected
*				mode pointers etc.
*
****************************************************************************/
{
	if(VESABufSel)
		FreeLowMem(VESABufSel);
	if(readBank)
		free(readBank);
	if(writeBank)
		free(writeBank);
}


int initSuperVGA(void)
/****************************************************************************
*
* Function:     initSuperVGA
* Returns:      VBE version number for the SuperVGA (0 if no SuperVGA).
*
* Description:  Detects if a VESA VBE compliant SuperVGA is out there, and
*               initialises the library if one is. The VBE version number
*               is specified with the major version number in the high
*               byte and the minor version number in the low byte. So
*               version 1.2 is the number 0x102.
*
****************************************************************************/
{
	VgaInfoBlock    vgaInfo;
	union REGS      regs;
	UINT			i;

	/* Allocate a global buffer for communicating with the VESA VBE */

	if(NULL==(VESABuf=GetLowMem(1024, &VESABufSel)))
		Error(errLoMem, EMARK);

	//atexit(exitSuperVGA);			//freeing of all shits at exit

	VESABufSeg = (UINT) VESABuf >> 4;

	vgaInfo.VESASignature = 'BSEV';

    regs.x.eax = 0x4F00;     /* Get SuperVGA information */
	CallVBE(&regs, &vgaInfo, sizeof(vgaInfo));

	if (regs.w.ax != 0x004F)
		return FALSE;
	if (vgaInfo.VESASignature != 'ASEV')
		return FALSE;

	memory = vgaInfo.TotalMemory;

	i=  vgaInfo.OEMStringPtr >> 12;			//segment
	i+= vgaInfo.OEMStringPtr & 0xffff;		//ofset
	memccpy(OEMString, (char *) i, 0, 80);

	i=  vgaInfo.VideoModePtr >> 12;			//segment
	i+= vgaInfo.VideoModePtr & 0xffff;		//ofset
	modeList = (USHORT *) i;

	return (vgaInfo.VESAVersion);
}


void computePageInfo(ModeInfoBlock *modeInfo,UINT *maxpage, UINT *pagesize)
/****************************************************************************
*
* Function:     computePageInfo
* Parameters:   modeInfo    - Pointer to valid mode information block
*               maxpage     - Number of display pages - 1
*               pagesize    - Size of each logical display page in bytes
*
* Description:  Computes the number of image pages and size of each image
*               page for a specified video mode.
*
****************************************************************************/
{
    SINT    memsize,size;

	memsize = memory * 1024;

	size = modeInfo->BytesPerScanLine * modeInfo->YResolution;
    size = (size + 0xFFFF) & 0xFFFF0000;

    if (size <= memsize)
        *maxpage = (memsize / size) - 1;
    else
        *maxpage = 0;
    *pagesize = size;
}


int getSuperVGAModeInfo(USHORT mode,UINT *xres,UINT *yres,
    UINT *bytesperline,UINT *bitsperpixel,UINT *memmodel,UINT *maxpage,
    UINT *pagesize)
/****************************************************************************
*
* Function:     getSuperVGAModeInfo
* Parameters:   mode            - Mode to get information about
*               xres            - Place to store x resolution
*               yres            - Place to store y resolution
*               bytesperline    - Bytes per scanline
*               bitsperpixel    - Place to store bits per pixel (2^n colors)
*               memmodel        - Memory model for mode (planar, packed etc)
*               maxpage         - Number of display pages - 1
*               pagesize        - Size of each logical display page in bytes
* Returns:      True if mode number was valid, false if not.
*
* Description:  Obtains information about a specific video mode from the
*               VBE. You should use this function to find the video mode
*               you wish to set, as the new VBE 2.0 mode numbers may be
*               completely arbitrary.
*
****************************************************************************/
{
    ModeInfoBlock   modeInfo;
	union REGS      regs;

	regs.x.eax = 0x4F01;				/* Get mode information         */
	regs.x.ecx = mode;
	CallVBE(&regs, &modeInfo, sizeof(modeInfo));
	if (regs.w.ax != 0x004F)
		return FALSE;

	modeInfo.WinBAttributes &= 0x7;
	twobanks = (modeInfo.WinBAttributes == 0x3);	//supported&readable

	if ((modeInfo.ModeAttributes & 0x1) == 0)
		return FALSE;

	*xres = modeInfo.XResolution;
	*yres = modeInfo.YResolution;
	*bytesperline = modeInfo.BytesPerScanLine;
	*memmodel = modeInfo.MemoryModel;
	*bitsperpixel = modeInfo.BitsPerPixel;
	computePageInfo(&modeInfo,maxpage,pagesize);
	return TRUE;
}


int setSuperVGAMode(USHORT mode)
/****************************************************************************
*
* Function:     setSuperVGAMode
* Parameters:   mode    - SuperVGA video mode to set.
* Returns:      True if the mode was set, false if not.
*
* Description:  Attempts to set the specified video mode. This routine
*               assumes that the library and SuperVGA have been initialised
*               with the initSuperVGA() routine first.
*
****************************************************************************/
{
    ModeInfoBlock   modeInfo;
	union REGS      regs;
	UINT            bitsperpixel,memmodel;

	regs.x.eax = 0x0F00;
	int386(0x10, &regs, &regs);
    oldMode = regs.w.ax & 0x7F;         /* Save old video mode          */
    old50Lines = FALSE;                 /* Default to 25 line mode      */
    if (oldMode == 0x3)
	{
        regs.x.eax = 0x1130;
        regs.x.ebx = 0;
        regs.x.edx = 0;
		int386(0x10,&regs,&regs);
        old50Lines = (regs.h.dl == 49);
    }

    regs.x.eax = 0x4F02;
    regs.x.ebx = mode;
	int386(0x10,&regs,&regs);      		/* Set the video mode           */
    if (regs.w.ax != 0x004F)
        return FALSE;

    getSuperVGAModeInfo(mode,&maxx,&maxy,&bytesperline,&bitsperpixel,
        &memmodel,&maxpage,&pagesize);
    maxx--; maxy--;

	regs.x.eax = 0x4F01;				/* Get mode information         */
	regs.x.ecx = mode;
	CallVBE(&regs, &modeInfo, sizeof(modeInfo));

	if(modeInfo.XResolution!=640)
		Error(errEnd,EMARK,"modeInfo.XResolution != 640\n");
		//return FALSE;
	//if(modeInfo.YResolution!=400)
	//	return FALSE;

	bankShift = 0;
	while ((64 >> bankShift) != modeInfo.WinGranularity)
		bankShift++;
	curBank = 0xff;

	/* Now set up the vectors to the appropriate bank switching routines.
	 * If the Universal VESA VBE is installed, we can move the bank
	 * switching routines from there into our own code space for speed
	 * (especially under protected mode).
	 */

	writeBank = readBank = NULL;
	{
		UCHAR	*addr;
		struct SREGS	sregs;

		regs.w.ax = 0x4F0A;
		regs.w.bx = 0xFE01;
		regs.w.dx = 0x0500;
		Rint386x(0x10, &regs, &regs, &sregs);
		if (regs.w.ax == 0x004F)
		{
			addr = (UCHAR *) ((sregs.es << 4) + regs.w.di);
			writeBank = malloc(regs.w.dx);
			memcpy(writeBank,addr,regs.w.dx);
		}

		regs.w.ax = 0x4F0A;
		regs.w.bx = 0xFE01;
		regs.w.dx = 0x0501;
		Rint386x(0x10, &regs, &regs, &sregs);
		if (regs.w.ax == 0x004F)
		{
			addr = (UCHAR *) ((sregs.es << 4) + regs.w.di);
			readBank = malloc(regs.w.dx);
			memcpy(readBank,addr,regs.w.dx);
		}
	}

	InGraphics=TRUE;
	if(bytesperline!=640)
		Error(errEnd,EMARK,"bytesperline != 640\n");
		//return FALSE;

	return TRUE;
}


void restoreMode(void)
/****************************************************************************
*
* Function:     restoreMode
*
* Description:  Restore the previous video mode in use before the SuperVGA
*               mode was set. This routine will also restore the 50 line
*               display mode if this mode was previously set.
*
****************************************************************************/
{
	union REGS	regs;

	if(readBank)
		free(readBank);					/* Free the relocated reoutines	*/
	if(writeBank)
		free(writeBank);				/* if any were allocated		*/
	if (InGraphics)
	{
		if(oldMode!=-1)					//was old mode stored?
		{
			regs.x.eax = oldMode;
			int386(0x10,&regs,&regs);     /* Set the old video mode       */
			if (old50Lines)
			{
				regs.x.eax = 0x1112;
				regs.x.ebx = 0;
				int386(0x10,&regs,&regs);	/* Restore 50 line mode         */
			}
		}
		InGraphics = FALSE;
	}
}


int setSuperVGADisplayStart(int x,int y)
/****************************************************************************
*
* Function:     setDisplayStart
* Parameters:   x,y - Position of the first pixel to display
* Returns:		True if function was successful.
*
* Description:  Sets the new starting display position to implement
*               hardware scrolling.
*
****************************************************************************/
{
	union REGS  regs;

	regs.x.eax = 0x4F07;
	regs.x.ebx = 0x0000;
	regs.x.ecx = x;
	regs.x.edx = y;
	int386(0x10,&regs,&regs);
	if (regs.w.ax != 0x004F)
		return FALSE;
	return TRUE;
}


void setPalette(int start, int num, palette *palbuf)
/****************************************************************************
*
* Function:		setPalette
* Parameters:	start	- Starting index number
*				num		- Number of entries to program
*				palbuf	- Buffer of palette values to program
*
* Description:	Sets the palette values. The values should be in the
*				range 0-63 if the palette is in the 6 bit mode, or 0-255
*				if the palette is in the 8 bit mode. The palette is
*				programmed via the BIOS.
*
****************************************************************************/
{
	union REGS		regs;
	struct SREGS	sregs;

	regs.x.eax = 0x1012;
	regs.x.ebx = start;
	regs.x.ecx = num;
	sregs.es = VESABufSeg;
	regs.x.edx = 0;
	memcpy(VESABuf, palbuf, num * 3);
	Rint386x(0x10, &regs, &regs, &sregs);
}


void _EMU_line(int x1,int y1,int x2,int y2,long color)
/****************************************************************************
*
* Function:     line
* Parameters:   x1,y1       - First endpoint of line
*               x2,y2       - Second endpoint of line
*               color       - Color to draw the line in
*
* Description:  Scan convert a line segment using the MidPoint Digital
*               Differential Analyser algorithm.
*
****************************************************************************/
{
	int     d;                      /* Decision variable                */
	int     dx,dy;                  /* Dx and Dy values for the line    */
	int     Eincr,NEincr;           /* Decision variable increments     */
	int     yincr;                  /* Increment for y values           */
	int     t;                      /* Counters etc.                    */

	dx = abs(x2 - x1);
	dy = abs(y2 - y1);

	if (dy <= dx) {

		/* We have a line with a slope between -1 and 1
		 *
         * Ensure that we are always scan converting the line from left to
         * right to ensure that we produce the same line from P1 to P0 as the
         * line from P0 to P1.
         */

        if (x2 < x1) {
            t = x2; x2 = x1; x1 = t;    /* Swap X coordinates           */
            t = y2; y2 = y1; y1 = t;    /* Swap Y coordinates           */
            }

        if (y2 > y1)
            yincr = 1;
        else
            yincr = -1;

        d = 2*dy - dx;              /* Initial decision variable value  */
        Eincr = 2*dy;               /* Increment to move to E pixel     */
        NEincr = 2*(dy - dx);       /* Increment to move to NE pixel    */

        putPixel(x1,y1,color);      /* Draw the first point at (x1,y1)  */

        /* Incrementally determine the positions of the remaining pixels
         */

        for (x1++; x1 <= x2; x1++) {
            if (d < 0) {
                d += Eincr;         /* Choose the Eastern Pixel         */
                }
            else {
                d += NEincr;        /* Choose the North Eastern Pixel   */
                y1 += yincr;        /* (or SE pixel for dx/dy < 0!)     */
                }
            putPixel(x1,y1,color);  /* Draw the point                   */
            }
        }
    else {

        /* We have a line with a slope between -1 and 1 (ie: includes
         * vertical lines). We must swap our x and y coordinates for this.
         *
         * Ensure that we are always scan converting the line from left to
         * right to ensure that we produce the same line from P1 to P0 as the
         * line from P0 to P1.
         */

        if (y2 < y1) {
            t = x2; x2 = x1; x1 = t;    /* Swap X coordinates           */
            t = y2; y2 = y1; y1 = t;    /* Swap Y coordinates           */
            }

        if (x2 > x1)
            yincr = 1;
        else
            yincr = -1;

        d = 2*dx - dy;              /* Initial decision variable value  */
        Eincr = 2*dx;               /* Increment to move to E pixel     */
        NEincr = 2*(dx - dy);       /* Increment to move to NE pixel    */

        putPixel(x1,y1,color);      /* Draw the first point at (x1,y1)  */

        /* Incrementally determine the positions of the remaining pixels
         */

        for (y1++; y1 <= y2; y1++) {
            if (d < 0) {
                d += Eincr;         /* Choose the Eastern Pixel         */
                }
            else {
                d += NEincr;        /* Choose the North Eastern Pixel   */
                x1 += yincr;        /* (or SE pixel for dx/dy < 0!)     */
                }
            putPixel(x1,y1,color);  /* Draw the point                   */
            }
        }
}


void writeText(int x,int y,char *str,int color)
/****************************************************************************
*
* Function:     writeText
* Parameters:   x,y     - Position to begin drawing string at
*               str     - String to draw
*
* Description:  Draws a string using the BIOS 8x16 video font by plotting
*               each pixel in the characters individually. This should
*               work for all video modes.
*
****************************************************************************/
{
    UCHAR           byte;
    int             i,j,k,length,ch;
	UCHAR          	*font;

	font = font8x16;
    length = strlen(str);
    for (k = 0; k < length; k++) {
        ch = str[k];
        for (j = 0; j < 16; j++) {
            byte = *(font + ch * 16 + j);
            for (i = 0; i < 8; i++) {
                if ((byte & 0x80) != 0)
                    putPixel(x+i,y+j,color);
                byte <<= 1;
                }
            }
        x += 8;
		}
}
