
//#define ZFORTIFY 1

//ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
//³                             SYSTEM HEADERS                               ³
//ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´

#ifndef _STDLIB_INCLUDED
#define _STDLIB_INCLUDED
#include <stdlib.h>
#endif

#ifndef _STDIO_INCLUDED
#define _STDIO_INCLUDED
#include <stdio.h>
#endif

#ifndef _CONIO_INCLUDED
#define _CONIO_INCLUDED
#include <conio.h>
#endif

#ifndef _TIME_INCLUDED
#define _TIME_INCLUDED
#include <time.h>
#endif

#ifndef _STRING_INCLUDED
#define _STRING_INCLUDED
#include <string.h>
#endif

#ifndef _MALLOC_INCLUDED
#define _MALLOC_INCLUDED
#include <malloc.h>
#endif

#ifndef _FCNTL_INCLUDED
#define _FCNTL_INCLUDED
#include <fcntl.h>
#endif

#ifndef _DOS_INCLUDED
#define _DOS_INCLUDED
#include <dos.h>
#endif

#ifndef _I86_INCLUDED
#define _I86_INCLUDED
#include <i86.h>
#endif

#ifndef _STDARG_INCLUDED
#define _STDARG_INCLUDED
#include <stdarg.h>
#endif


#ifndef _CTYPE_INCLUDED
#define _CTYPE_INCLUDED
#include "ctype.h"
#endif


/*
#ifdef	__cplusplus
#ifndef _IOSTREAM_INCLUDED
#define _IOSTREAM_INCLUDED
#include <iostream.h>
#endif
#endif
*/

//ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´
//³                          NON C++ CODE START                              ³
//ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´

#ifdef	__cplusplus
extern "C" {
#endif
							// Typedefs, macros,...
#ifndef _DEFINES_INCLUDED
#define _DEFINES_INCLUDED
#include "defines.h"
#endif
							// low level system code
#ifndef __SYSTEM_INCLUDED
#define __SYSTEM_INCLUDED
#include "_system.h"
#endif

#ifndef _SVGA_INCLUDED
#define _SVGA_INCLUDED
#include "svga.h"
#endif


#ifdef	__cplusplus
}
#endif

//ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´
//³                           NON C++ CODE END                               ³
//ÆÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍµ
//³                            C++ CODE START                                ³
//ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´

#ifdef	__cplusplus

#ifdef ZFORTIFY
#ifndef _ZFORTIFY_INCLUDED
#define _ZFORTIFY_INCLUDED
#include "ufortify.hpp"
#include "zfortify.hpp"
#endif
#endif

class Profiler;

#ifndef _OBJENUMS_INCLUDED
#define _OBJENUMS_INCLUDED
#include "objenums.h"
#endif

#ifndef _SYSTEM_INCLUDED
#define _SYSTEM_INCLUDED
#include "system.h"
#endif

#ifndef _COORDS_INCLUDED
#define _COORDS_INCLUDED
#include "coords.h"
#endif

#ifndef _EVENT_INCLUDED
#define _EVENT_INCLUDED
#include "event.h"
#endif

#ifndef _RESOURCE_INCLUDED
#define _RESOURCE_INCLUDED
#include "resource.h"
#endif

#ifndef _DIALOG_INCLUDED
#define _DIALOG_INCLUDED
#include "dialog.h"
#endif

#ifndef _BOUNDSTK_INCLUDED
#define _BOUNDSTK_INCLUDED
#include "boundstk.h"
#endif

#ifndef _WORLDMAP_INCLUDED
#define _WORLDMAP_INCLUDED
#include "worldmap.h"
#endif

//#ifndef _OBJECT_INCLUDED
//#define _OBJECT_INCLUDED
//#include "object.h"
//#endif


#ifndef _PROFILER_INCLUDED
#define _PROFILER_INCLUDED
#include "profiler.h"
#endif


#ifndef _GLOBDTA_INCLUDED
#define _GLOBDTA_INCLUDED
#include "globdata.h"
#endif

#endif
