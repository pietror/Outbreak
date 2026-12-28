
//world
#define MAXYSIZE = 512;
#define MAXXSIZE = 512;


//shape header size
#define SHAPEHDRSIZE 	8

#define KBDQUEUESIZE	32
#define MEMORY_PAGE_SIZE 4096

//windows
#define SCREENMAXX 639
#define SCREENMAXY 399

#define TOPBORDERSIZE 12
#define BORDERSIZE 6
#define BORDERCOLOR 6


#define RESADDFILES 10							//directory granularity
#define RESNEWFILES 5							//initial size of directory

#define MINHIMEM (1024 * 1024)					//minimum of HiMem to run=2Mb

#define max(a,b)  (((a) > (b)) ? (a) : (b))
#define min(a,b)  (((a) < (b)) ? (a) : (b))


//------- PROFILER ------------------------------
//
#ifdef NDEBUG
 #define PROFMARK1(p1) ((void)0)
 #define PROFMARK2(p1, p2) ((void)0)
 #define PROFMARK3(p1, p2, p3) ((void)0)
#else
 #define PROFMARK1(p1)	prof.mark((p1))
 #define PROFMARK2(p1, p2)	prof.mark((p1), (p2))
 #define PROFMARK3(p1, p2, p3)	prof.mark(p1, p2, p3)
#endif
//------------------------------------------------



typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned int UINT;

typedef signed char SCHAR;
typedef signed short SSHORT;
typedef signed int SINT;

enum BOOL { TRUE = 1, FALSE = 0 };

typedef union REGS _REGS;
typedef struct SREGS _SREGS;


typedef struct
{
	USHORT	xsize;
	USHORT	ysize;
	SSHORT	xoffset;
	SSHORT	yoffset;
	UCHAR	data;

} BITMAP;


typedef BITMAP* SHAPE;

typedef unsigned short SHPHANDLE;


