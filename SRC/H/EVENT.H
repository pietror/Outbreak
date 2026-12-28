


struct VsyncEventType
{
	USHORT	skipped;
};


class SPoint;
struct MouseEventType
{
	char	buttons;
	BOOL	doubleClick;
	SPoint	where;
};

struct KeyEventType
{
	char	keyCode;
};

class Window;
struct MessageEventType
{
	int command;
	union
	{
		void	*infoPtr;
		Window	*WinPtr;
		long	infoLong;
		USHORT	infoWord;
		int		infoInt;
		char	infoByte;
		char	infoChar;
	};
};

struct Event
{
	UINT what;
	union
	{
		VsyncEventType	vsync;
		MouseEventType	mouse;
		KeyEventType	key;
		MessageEventType message;
	};

	BOOL GetVsyncEvent();
	BOOL GetMouseEvent();
	BOOL GetKeyEvent();
	BOOL GetPlayerCtrlEvent();
};

void InitVsyncClock();
void PageFlip();

extern int	VideoPage;
extern UINT	TotalPageFlips;
extern UINT	fps, rfps;			//fps are relative, rfps are physical!
extern Timer 	TotalTime;




