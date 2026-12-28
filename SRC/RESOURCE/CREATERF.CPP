//#define CREATERES 1
#include "tb.h"

// This file will be compiled only for RESOURCE COMPILER - code for creating RF


#ifdef CREATERES

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::WriteDirectory                                                  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
BOOL Resource::WriteDirectory()
{
	UINT	writed;

	_dos_seek( fHandle, dirStart );			//get to defined directory start
	_dos_write( fHandle, Directory, sizeof(DirEntry) * maxFiles, &writed );
	_dos_write( fHandle, &maxFiles, sizeof(maxFiles), &writed );

	return(TRUE);
}

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::PutMem                                                          */
/*                                                                           */
/*---------------------------------------------------------------------------*/
BOOL Resource::PutMem(char *object, UINT size, char *name, ResTypes type)
{
	UINT writed;

	if(strlen(name) >= 13)
		return(FALSE);

	for(UINT i = 0; i < maxFiles; i++)
	{
		if(Directory[i].size == 0)			//direntry is unused
		{

			Directory[i].size = size;
			Directory[i].pos = dirStart;
			Directory[i].type = (char) type;
			strcpy(Directory[i].fname, name);

			dirStart += size;

			_dos_seek( fHandle, Directory[i].pos );
			_dos_write( fHandle, object, size, &writed );
			Changed = TRUE;

			return(TRUE);
		}
	}
	//here we get only if Directory is too small, so we'll try to increase it...

	DirEntry *tmpDir = new DirEntry[maxFiles + RESADDFILES];
	if (tmpDir==0)
		return(FALSE);
	//memset(tmpDir + sizeof(DirEntry) * maxFiles, 0, sizeof(DirEntry) * RESADDFILES);
	memcpy (tmpDir, Directory, sizeof(DirEntry) * maxFiles);

	delete Directory;
	Directory = tmpDir;

	Directory[maxFiles].size = size;
	Directory[maxFiles].pos = dirStart;
	Directory[maxFiles].type = (char) type;
	strcpy(Directory[maxFiles].fname, name);
	dirStart += Directory[maxFiles].size;

	_dos_seek( fHandle, Directory[maxFiles].pos );
	_dos_write( fHandle, object, size, &writed );

	Changed = TRUE;
	maxFiles += RESADDFILES;

	return(TRUE);
}

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::Put                                                             */
/*                                                                           */
/*---------------------------------------------------------------------------*/
BOOL Resource::Put(char *string, char *name )
{
	return PutMem( string, strlen(string)+1, name, resTypeString);
}

#endif

