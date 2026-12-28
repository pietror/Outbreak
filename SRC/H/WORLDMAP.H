

extern "C"
{
	extern short XDirVectors[], YDirVectors[];
}


struct TypeFlagEntry
{
	int	xsize, ysize, zsize;
};



class MapNode
{
public:
	MapNode		*Next;
	MapNode		*Prev;
	WPoint		wp;
	SHPHANDLE	Shape;
	USHORT		Frame;
	char		NodeType;

	MapNode() {};
	MapNode(WPoint& iwp, SHPHANDLE shp, USHORT frm) {wp=iwp;Shape=shp;Frame=frm;};
};

struct YPointer
{
	YPointer	*Prev;
	YPointer	*Next;
	MapNode		*Node;

	int			y;
	int			RefCnt;			//# of references
};

class AnimSeqTab;
struct	AnimEvTab
{
	int			Mask;
	AnimSeqTab	*STab;
};
// AnimEvTab[0].Mask = Entries in tab (exc. this)
// AnimEvTab[x].Mask = objcmdNone - switch at end of anim loop



struct AnimSeqTab
{
	char		*FromName;
	char		*ToName;

	SHPHANDLE	From, To;
	short		Speed;
	AnimEvTab	*Events;
};



class Object
{
public:

	Object();
	//~Object() {};

	MapNode		node;
	YPointer	*Yptr;

	int			LongX, LongY, LongZ;
	SHPHANDLE	FirstPhase, LastPhase;
	int			Phase, MaxPhase;
	short		Dir, MaxDir;

	int			AnimFrame, AnimPhysFrame;
	AnimSeqTab	*AnimSTab;
	BOOL		AnimCountUp;
	int			PendingCmd;

	void Remove();
	void Insert();
	void SwitchAnim();
	void handleEvent( Event& event );
	void Redraw();

};

class ObjPlayer : public Object
{
	AnimSeqTab	SeqTabStandStill,
				SeqTabDraw,
				SeqTabStandDraw,
				SeqTabUnDraw,
				SeqTabSRStep,
				SeqTabRSStep;

	AnimEvTab	EvTabStandStill[3],
				EvTabDraw[2],
				EvTabStandDraw[2],
				EvTabUnDraw[2],
				EvTabSRStep[2],
				EvTabRSStep[2];

public:
	ObjPlayer();
};


class WorldMap : public Window
{

public:
	WorldMap::WorldMap();
	virtual WorldMap::~WorldMap();

	WorldToScreen(WPoint wp, SPoint& sp);
	ScreenToWorld(SPoint sp, WPoint& wp);

	YPointer *UpdateYPointers(MapNode *worknode);
	void InsertNode(WPoint& wp, SHPHANDLE Shape, USHORT Frame, NodeTypes type);
	void InsertNode(MapNode *node, MapNode *from);
	MapNode *SearchNode(WPoint& wp);
	int CountNodes(MapNode *node);
	int CheckMap();
	void DisposeMap();

	LoadMap(char * fName);
	SaveMap(char * fName);
	DumpMap(char * fName);

	void SwapNodes(MapNode *p1, MapNode *p2);
	void SortMap();
	void DrawBoundBox();


	ShowNode(MapNode *current);
	virtual void show();
	virtual void RedrawAll();
	virtual void handleEvent( Event& event );
	virtual int execute();


	MapNode	*MapDrawHead;
	MapNode	*MapDrawTail;

	YPointer *YPointersHead;
	YPointer *YPointersTail;

	TypeFlagEntry *TypeFlags;


	SPoint ScreenStart;
	int	ClsFlag;

	BoundStack *ChangedBounds;
	BoundStack *PPChangedBounds;
	BoundStack *OptChangedBounds;

	ObjPlayer	*Player;
	Object		*NPC;

};




/*---------------------------------------------------------------------------*/
/*                                                  Created: 26-JAN-95 04:47 */
/* WorldToScreen                                                             */
/*                                                                           */
/*---------------------------------------------------------------------------*/
inline WorldMap::WorldToScreen(WPoint wp, SPoint& sp)
{
	sp.x = wp.x - wp.y;
	sp.y = wp.y + wp.x;

	sp.x /= 4;
	sp.y = sp.y / 8 - wp.z/4;
}


/*---------------------------------------------------------------------------*/
/*                                                  Created: 26-JAN-95 04:47 */
/* ScreenToWorld                                                             */
/*                                                                           */
/*---------------------------------------------------------------------------*/
inline WorldMap::ScreenToWorld(SPoint sp, WPoint& wp)
{
	sp.x = sp.x * 4;
	sp.y = sp.y * 8;

	wp.x = (sp.x + sp.y) / 2;
	wp.y = wp.x - sp.x;
}



