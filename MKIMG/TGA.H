

#define TGAHEADERSIZE 18
#define OUTXSIZE 700
#define OUTYSIZE 3500
#define OUTTGANAME "out.tga"
#define INTGANAME "img256.tga"
#define PALNAME "gamepal.pal"

#define WORD unsigned short
#define BYTE unsigned char
#define DWORD unsigned int


extern int		RTgaXsize, RTgaYsize;
extern int		WTgaXsize, WTgaYsize;
extern char		*RTgaImg, *WTgaImg;

void GetTga(char *name);
void GetTgaHeader(char *name);
void OpenWTga(char *name, int Xsize, int Ysize);
void CloseWTga(void);
void InsertTga(int xpos, int ypos);

void GetTga256(char *name);
void CloseRTga(void);
void SavePal(char *fname);
void SaveImg(char *fname, int xpos, int ypos, int xsize, int ysize);
void FilterColors256(int Treshold);
void FilterColors24b(int Treshold);

