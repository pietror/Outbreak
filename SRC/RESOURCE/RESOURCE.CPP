
#include "tb.h"



//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::CONSTRUCTOR                                                     */
/*                                                                           */
/*---------------------------------------------------------------------------*/
Resource::Resource(char *name)
{
	fHandle=0;
	fName=name;

#ifdef CREATERES
	Changed = FALSE;
#endif
	if(_dos_open( fName, O_RDONLY, &fHandle) != 0)
	{
#ifdef CREATERES
	//Create NEW ResourceFile
		if(_dos_creat(fName, _A_NORMAL, &fHandle) != 0)
			Error(errFile, EMARK, fName);
		Changed = TRUE;
		dirStart = 0;
		maxFiles = RESNEWFILES;
		Directory = new DirEntry[maxFiles];		//constructor of direntry clears
#else
		Error(errFile, EMARK, fName);
#endif
	}
	else
	{
		UINT readed;

		fSize = _dos_fsize(fHandle);
		_dos_seek( fHandle, fSize - sizeof(maxFiles) );
		_dos_read( fHandle, &maxFiles, sizeof(maxFiles), &readed );

		Directory = new DirEntry[maxFiles];
		dirStart = fSize - (maxFiles * sizeof(DirEntry)) - sizeof(maxFiles);
		_dos_seek( fHandle, dirStart );
		_dos_read( fHandle, Directory, sizeof(DirEntry) * maxFiles, &readed );

		//SHAPE cache initialization
		ShapeCache = new ShapeCacheItem[maxFiles];
		for(UINT i = 0; i < maxFiles; i++)
		{
			if(Directory[i].size!=0)
			{
				strcpy(ShapeCache[i].name, Directory[i].fname);
				ShapeCache[i].accessed = 0;
				ShapeCache[i].respos = Directory[i].pos;
				ShapeCache[i].ressize = Directory[i].size;
				ShapeCache[i].shape = NULL;
			}
			else
			{
				ShapeCache[i].name[0] = '\0';
				ShapeCache[i].accessed = 0;
				ShapeCache[i].respos = 0;
				ShapeCache[i].ressize = 0;
				ShapeCache[i].shape = NULL;
			}
		}
	}
}


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::DESTRUCTOR                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
Resource::~Resource()
{
	#ifdef CREATERES
		if (Changed) WriteDirectory();
	#endif
	Close();
}



//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::Close                                                           */
/*                                                                           */
/*---------------------------------------------------------------------------*/
Resource::Close()
{
	if (fHandle)
	{
		_dos_close(fHandle);
		delete Directory;
		fHandle = 0;
	}
	if(ShapeCache)
		delete ShapeCache;
}

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::Get(name)                                                             */
/*                                                                           */
/*---------------------------------------------------------------------------*/
void *Resource::Get( char *name )
{
	UINT readed, pos, size;

	if(!DirInfo(name, pos, size))
		Error(errResOFile, EMARK, name);		//can't open

	void *object = (void *) new char[size];

	_dos_seek( fHandle, pos );
	_dos_read( fHandle, object, size, &readed );
	if(readed != size)
		Error(errResRFile, EMARK, name);
	return(object);
}


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::LoadShape(handle)                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
SHAPE *Resource::LoadShape( SHPHANDLE index )
{
	UINT readed, pos, size;

	SHAPE* object = (SHAPE*) new char[ShapeCache[index].ressize];

#ifndef CREATERES
	//Prof->mark("Resource::LoadShape", (int) index, ShapeCache[index].name);
#endif

	if(index > maxFiles || ShapeCache[index].name[0] == '\0')
		Error(errResRFile, EMARK, itoa(index, "              ",10));

	_dos_seek( fHandle, ShapeCache[index].respos );
	_dos_read( fHandle, (char *) object, ShapeCache[index].ressize, &readed );
	if(readed != ShapeCache[index].ressize)
		Error(errResRFile, EMARK, ShapeCache[index].name);

	UINT cnt = (UINT) object[0];
	char *base = (char *) object;

	//fixup
	for (UINT i=1; i <= cnt; i++)
		object[i] = (BITMAP *) (UINT)((UINT)base + (UINT)object[i]);

	ShapeCache[index].shape = object;
	ShapeCache[index].accessed = 0;

	return(object);
}

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::GetShapeHandle(name)                                            */
/*                                                                           */
/*---------------------------------------------------------------------------*/
SHPHANDLE Resource::GetShapeHandle(char *name)
{
	for(SHPHANDLE i = 0; i < maxFiles; i++)
		if(ShapeCache[i].ressize != 0 && strcmpi(ShapeCache[i].name, name) == 0 )
			return(i);
	Error(errResOFile, EMARK, name);
	return(0);						//not found
}

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::DirInfo                                                         */
/*                                                                           */
/*---------------------------------------------------------------------------*/
BOOL Resource::DirInfo(char *name, UINT& pos, UINT& size)
{
	for(UINT i = 0; i < maxFiles; i++)
	{
		if(Directory[i].size != 0 && strcmpi(Directory[i].fname, name) == 0 )
		{	//found

			pos = Directory[i].pos;
			size= Directory[i].size;
			return(TRUE);
		}
	}
	Error(errResOFile, EMARK, name);
	return(FALSE);		//not found
}

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 11-MAY-95 03:03 */
/* Resource::IsShape                                                         */
/*                                                                           */
/*---------------------------------------------------------------------------*/
BOOL Resource::IsShape(SHPHANDLE shp)
{
	if(Directory[shp].type == resTypeShape)
		return(TRUE);
	else
		return(FALSE);
}


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 25-APR-95 15:56 */
/* Resource::ShapeInfo                                                       */
/*                                                                           */
/*---------------------------------------------------------------------------*/
BOOL Resource::ShapeInfo(char *name, UINT& pos, UINT& size, UINT& i)
{
	for(i = 0; i < maxFiles; i++)
	{
		if(ShapeCache[i].ressize != 0 && strcmpi(ShapeCache[i].name, name) == 0 )
		{	//found
			pos = ShapeCache[i].respos;
			size= ShapeCache[i].ressize;
			return(TRUE);
		}
	}
	Error(errResOFile, EMARK, name);
	return(FALSE);		//not found
}
