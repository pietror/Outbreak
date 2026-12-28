
#include "tb.h"


UINT LargestFreeMem()
{
    union REGS regs;
    struct SREGS sregs;

	UINT buf[48/4];

    regs.x.eax = 0x00000500;
    memset( &sregs, 0, sizeof(sregs) );
    sregs.es = FP_SEG( &buf );
    regs.x.edi = FP_OFF( &buf );

    int386x( 0x31, &regs, &regs, &sregs );
	return(buf[0]);
}

