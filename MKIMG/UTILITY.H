
typedef struct {
    unsigned LargestBlockAvail;
    unsigned MaxUnlockedPage;
    unsigned LargestLockablePage;
    unsigned LinAddrSpace;
    unsigned NumFreePagesAvail;
    unsigned NumPhysicalPagesFree;
    unsigned TotalPhysicalPages;
    unsigned FreeLinAddrSpace;
    unsigned SizeOfPageFile;
    unsigned Reserved[3];
} _meminfo;

extern _meminfo MemInfo;


void *GetMem(size_t size);
void FreeMem(void *block);

char *StrDup(char *str);

FILE *FopenRb(char *name);
FILE *FopenRt(char *name);
FILE *FopenWb(char *name);
FILE *FopenWbu(char *name);
FILE *FopenWt(char *name);


int GetFreeMem();
int GetLargestFreeMem();

