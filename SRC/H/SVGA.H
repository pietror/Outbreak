
/* SuperVGA information block */

typedef struct {
    UINT    VESASignature;          /* 'VESA' 4 byte signature          */
	USHORT  VESAVersion;            /* VBE version number               */
	UINT	OEMStringPtr;           /* Far pointer to OEM string        */
	UINT    Capabilities;           /* Capabilities of video card       */
	UINT	VideoModePtr;           /* Far pointer to supported modes   */
	USHORT  TotalMemory;            /* Number of 64kb memory blocks     */
    char    reserved[232];          /* Pad to 256 byte block size       */
    } VgaInfoBlock;

/* SuperVGA mode information block */

typedef struct {
	USHORT  ModeAttributes;         /* Mode attributes                  */
	char    WinAAttributes;         /* Window A attributes              */
	char    WinBAttributes;         /* Window B attributes              */
	USHORT  WinGranularity;         /* Window granularity in k          */
	USHORT  WinSize;                /* Window size in k                 */
	USHORT  WinASegment;            /* Window A segment                 */
	USHORT  WinBSegment;            /* Window B segment                 */
	UINT    WinFuncPtr;             /* Far pointer to window function   */
	USHORT  BytesPerScanLine;       /* Bytes per scanline               */
	USHORT  XResolution;            /* Horizontal resolution            */
	USHORT  YResolution;            /* Vertical resolution              */
	char    XCharSize;              /* Character cell width             */
    char    YCharSize;              /* Character cell height            */
    char    NumberOfPlanes;         /* Number of memory planes          */
    char    BitsPerPixel;           /* Bits per pixel                   */
    char    NumberOfBanks;          /* Number of CGA style banks        */
    char    MemoryModel;            /* Memory model type                */
    char    BankSize;               /* Size of CGA style banks          */
    char    NumberOfImagePages;     /* Number of images pages           */
    char    res1;                   /* Reserved                         */
    char    RedMaskSize;            /* Size of direct color red mask    */
    char    RedFieldPosition;       /* Bit posn of lsb of red mask      */
    char    GreenMaskSize;          /* Size of direct color green mask  */
    char    GreenFieldPosition;     /* Bit posn of lsb of green mask    */
    char    BlueMaskSize;           /* Size of direct color blue mask   */
    char    BlueFieldPosition;      /* Bit posn of lsb of blue mask     */
    char    RsvdMaskSize;           /* Size of direct color res mask    */
    char    RsvdFieldPosition;      /* Bit posn of lsb of res mask      */
    char    DirectColorModeInfo;    /* Direct color mode attributes     */
    char    res2[216];              /* Pad to 256 byte block size       */
	} ModeInfoBlock;

#define	getShort(a)	(*((short*)&(a)))
#define	getLong(a)	(*((long*)&(a)))



/*--------------------------- Global Variables ----------------------------*/

extern UINT	   InGraphics;				//if graphics is already on
extern UINT    maxx,maxy,memory;
extern UINT    maxpage,bytesperline,bytesperpixel;
extern UCHAR   twobanks;
extern USHORT  *modeList;
extern char    OEMString[];

extern int	   oldMode;		              // Old video mode number
extern UCHAR   old50Lines;                 // Was old mode 80x50?
extern UCHAR   curBank;                    // Current read/write bank
extern UCHAR   bankShift;                 	// Bank granularity adjust factor
extern UINT    pagesize;                   // Page size for current mode
extern void    *writeBank;					// Pointer to write bank routine
extern void    *readBank;					// Pointer to read bank routine

typedef struct {
	UCHAR	red;
	UCHAR	green;
	UCHAR	blue;
	} palette;

/*------------------------- Function Prototypes ---------------------------*/


/* In svga.c */

extern int 		initSuperVGA(void);
extern void		exitSuperVGA(void);
extern int 		setSuperVGAMode(USHORT mode);
extern void 	restoreMode(void);
extern int 		setSuperVGADisplayStart(int x,int y);
extern void 	setPalette(int start, int num, palette *palbuf);
extern void 	writeText(int x,int y,char *str,UINT color);


/* In svga.asm */

void cdecl setActivePage(int page);
void cdecl setVisualPage(int page);
void cdecl setBank(int bank);
void cdecl setReadBank(int bank);

void cdecl putPixel(int x,int y,int color);
void cdecl cls(int color);
void cdecl line(int x1,int y1,int x2,int y2,int color);

int cdecl PushClipBounds(UINT LB, UINT RB, UINT TB, UINT BB);
int cdecl PopClipBounds(void);
int cdecl putShape(int x, int y, BITMAP *bitmap);
int cdecl rectFill(UINT x, UINT y, UINT xsize, UINT ysize, UINT color);

void cdecl WaitForVsyncStart(void);
void cdecl WaitForVsyncEnd(void);


extern int TopBound;
extern int BottomBound;
extern int LeftBound;
extern int RightBound;

//_PAL.ASM

void cdecl SetRGB(int reg,int red,int green,int blue);
void cdecl SetPal(char *paldata,int from,int to,int sync);

