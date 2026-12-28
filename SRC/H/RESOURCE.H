//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 18-APR-95 22:49 */
/* CLASS: ShapeCacheItem                                                     */
/*                                              Last Change: 18-APR-95 22:49 */
/*---------------------------------------------------------------------------*/
class ShapeCacheItem
{
public:
	SHAPE*	shape;					//ONLY ShapeCache owns the shape!!!
	UINT	flags;
	char	name[13];				//name of shape file in resource
	UINT	locked;					//shape can't be swapped out
	UINT	accessed;				//access count (after loading)
	UINT	framenum;				//system frame # when loaded
	UINT	respos;					//position in RF
	UINT	ressize;				//size in RF


};

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 18-APR-95 22:49 */
/* CLASS: DirEntry                                                           */
/*                                              Last Change: 18-APR-95 22:49 */
/*---------------------------------------------------------------------------*/
class DirEntry
{
public:
	DirEntry()	{pos=0; size=0;}		//constructor - so new will be cleared

	UINT		pos;					//position in RF of particular file
	UINT		size;					//size of particular file
	char		type;
	char		fname[13];				//file name (key) of particular file
};


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 18-APR-95 22:49 */
/* CLASS: Resource                                                           */
/*                                              Last Change: 18-APR-95 22:49 */
/*---------------------------------------------------------------------------*/
class ShpChooseWin;
class Resource
{
public:

	Resource(char *name);
	~Resource();
	Close();

	void*	Get( char *name );

	inline SHAPE*	GetShape( SHPHANDLE index );
	SHAPE*  LoadShape( SHPHANDLE index );
	SHPHANDLE GetShapeHandle( char *name );
	friend class ShpChooseWin;
	BOOL IsShape(SHPHANDLE shp);

private:

	BOOL	DirInfo(char *name, UINT& pos, UINT& size);
	BOOL	ShapeInfo(char *name, UINT& pos, UINT& size, UINT& i);

	char	*fName;							//name of Resource File
	int		fHandle;						//handle of Resource File
	UINT	maxFiles;						//max # of files in Directory
	UINT	dirStart;						//Position in RF where Dir start
	UINT	fSize;							//Resource File Size

	DirEntry* 		Directory;
	ShapeCacheItem* ShapeCache;



#ifdef CREATERES

public:
	BOOL	WriteDirectory();
	BOOL	PutMem(char *object, UINT size, char *name, ResTypes type);
	BOOL	Put(char *string, char *name);

private:
	BOOL	Changed;

#endif
};


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 15-APR-95 00:12 */
/* Resource::GetShape(handle)                                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
inline SHAPE *Resource::GetShape( SHPHANDLE index )
{
	if(ShapeCache[index].shape)
		return(ShapeCache[index].shape);
	else
		return LoadShape(index);
}



