
#include "tb.h"




WorldMap::LoadMap(char * fName)
{
	MapNode wnode;
	int		fHandle;
	UINT	readed;

	if(_dos_open( fName, O_RDONLY, &fHandle) != 0)
		Error(errFile, EMARK, fName);

	DisposeMap();

	for(;;)
	{
		_dos_read( fHandle, &wnode.wp.x, sizeof(wnode.wp.x), &readed );
		if(readed != sizeof(wnode.wp.x)) break;

		_dos_read( fHandle, &wnode.wp.y, sizeof(wnode.wp.y), &readed );
		if(readed != sizeof(wnode.wp.y)) break;

		_dos_read( fHandle, &wnode.wp.z, sizeof(wnode.wp.z), &readed );
		if(readed != sizeof(wnode.wp.z)) break;


		_dos_read( fHandle, &wnode.Shape, sizeof(wnode.Shape), &readed );
		if(readed != sizeof(wnode.Shape)) break;

		_dos_read( fHandle, &wnode.Frame, sizeof(wnode.Frame), &readed );
		if(readed != sizeof(wnode.Frame)) break;

		InsertNode(wnode.wp, wnode.Shape, wnode.Frame, nodeTile);
	}
	_dos_close(fHandle);
	CheckMap();
}





WorldMap::SaveMap(char * fName)
{
	MapNode *wnode;
	int		fHandle;
	UINT	writed;

	if(_dos_creat(fName, _A_NORMAL, &fHandle) != 0)
		Error(errFile, EMARK, fName);

	if(MapDrawHead)
	{
		for(wnode = MapDrawHead; wnode; wnode=wnode->Next)
		{
			if(wnode->NodeType == nodeTile)
			{
				_dos_write( fHandle, &wnode->wp.x, sizeof(wnode->wp.x), &writed );
				_dos_write( fHandle, &wnode->wp.y, sizeof(wnode->wp.y), &writed );
				_dos_write( fHandle, &wnode->wp.z, sizeof(wnode->wp.z), &writed );

				_dos_write( fHandle, &wnode->Shape, sizeof(wnode->Shape), &writed );
				_dos_write( fHandle, &wnode->Frame, sizeof(wnode->Frame), &writed );
			}
		}
	}

	_dos_close(fHandle);

}


WorldMap::DumpMap(char * fName)
{
	MapNode *wnode;
	FILE	*fo;
	int		count=0;

	if(NULL==(fo=fopen(fName,"wt")))
		Error(errFile, EMARK, fName);

	if(MapDrawHead)
	{
		for(wnode = MapDrawHead; wnode; wnode=wnode->Next)
		{
			fprintf(fo, "Node: %3i, X:%4i, Y:%4i, Z:%4i, Shp:%2i, Frm:%2i\n",
					count,
					wnode->wp.x, wnode->wp.y, wnode->wp.z,
					wnode->Shape, wnode->Frame );
			count++;
		}
	}

	fclose(fo);
}

