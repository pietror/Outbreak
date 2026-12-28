
void DumpWindows(Window *main);



class Window
{
public:

	Window(int inx=0, int iny=0, int inxs=1, int inys=1);
	virtual ~Window();

	void insert(Window *child);
	virtual BOOL Window::Remove(Window * which);
	Window* topmost();
	int phX();
	int phY();
	BOOL HasMouse(Event& event);

	Hide();
	UnHide();
	FlipHide();

	virtual void show();
	virtual void RedrawAll();
	virtual int execute();
	void getEvent(Event& event);
	virtual void Idle();
	virtual void handleEvent( Event& event );
	void clearEvent( Event& event );
	void putEvent( Event& event );

	Window	*next;						//next Window on this level
	Window	*owner;						//uplink (if any)
	Window	*Childs;					//downlink (if any)
	Window	*FocusedChild;
	Window	*Exclusive;					//exclusive routing to child
	int		xpos, ypos, xsize, ysize;	//coordinates are relative to owner!
	BOOL	framed;
	int		endState;
	Event	PendingEvent;
	UINT	Type;
	BOOL	hidden;
};


class WindowFrame : public Window
{
public:
	WindowFrame();
	virtual ~WindowFrame() {Window::~Window;};

	virtual void show();

	SHPHANDLE	shapenum;
	int	xframe, yframe;
	int	framewidth, frameheight;
};



//single frame of shape
class ShpFrameWin : public Window
{
public:
	ShpFrameWin(int inx, int iny, int inshp, int infrm);
	ShpFrameWin(int inx, int iny, char * inshpname, int infrm);
	virtual ~ShpFrameWin() {Window::~Window;};

	virtual void show();
	virtual void handleEvent( Event& event );

	SHPHANDLE	shapenum;
	int			framenum;
};


class ShapeWin : public Window
{
public:
	ShapeWin(int inx, int iny, int inxs, int inys, char *inshpname);
	ShapeWin(int inx, int iny, int inxs, int inys, SHPHANDLE inshp);
	virtual ~ShapeWin() {Window::~Window;};

	virtual void show();
	virtual void handleEvent( Event& event );

	SHPHANDLE	shapenum;
	int			totalframes;
};



class StatusLineWindow : public Window
{
public:

	StatusLineWindow();
	virtual ~StatusLineWindow() {Window::~Window;};

	virtual void show();
	virtual void RedrawAll();

	char	skip;
	char	line[80];

};


class WNodeInfoWin : public Window
{
public:

	WNodeInfoWin(int inx, int iny);
	virtual ~WNodeInfoWin() {Window::~Window;};

	virtual void show();
	virtual void handleEvent( Event& event );
	Set(WPoint& wp, int ixe, int iye, int ize);


	int		x, y, z;
	int		xe, ye, ze;
	char	buf[80];

	SHPHANDLE	shapenum;
	int			framenum;
	int			count;

	BOOL		dragging;
	SPoint		dragorigin;

};

class ShpChooseWin : public Window
{
public:
	ShpChooseWin(int inx, int iny);
	virtual ~ShpChooseWin() {Window::~Window;};

	virtual void show();
	virtual void handleEvent( Event& event );

	char	buf[80];
	int SelectedShape;
	int ListStartShape;
};


class Object;
class PlayerInfoWin : public Window
{
public:

	PlayerInfoWin(int inx, int iny);
	virtual ~PlayerInfoWin() {Window::~Window;};

	virtual void show();
	virtual void handleEvent( Event& event );
	void Set(Object& obj);


	int		x, y, z;
	int		xe, ye, ze;
	char	buf[80];

	SHPHANDLE	Shape;
	int			Frame;
	int			Phase;
	int			Dir;

	BOOL		dragging;
	SPoint		dragorigin;

};

class OffsAdjWin : public Window
{
public:
	OffsAdjWin(int inx, int iny, SHPHANDLE from, SHPHANDLE to);
	virtual ~OffsAdjWin() {Window::~Window;};

	void Dump(char *fname);
	virtual void show();
	virtual void handleEvent( Event& event );

	int	From, To;
	int Shape;
	int	Frame;
	int	xoffset, yoffset;
};

