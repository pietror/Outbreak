

/*
inline void *operator new(size_t size);

inline void *operator new(size_t size)
{
	MaximumAllocatedMemory+=size

*/

//mouse

class MouseDriver
{
public:
	MouseDriver();

	setShape(SHAPE* shp);
	Show();
	GetPos(int& x, int& y);
	GetPos(short& x, short& y);
	SetPos(int x, int y);
	GetChange(int& x, int& y);
	BOOL ButtonGoneDown();
	BOOL ButtonGoneUp();
	WaitReleaseButton();
	WaitMouseClick();

//private:

	ReadMouse();

	SHAPE* shape;
	int	MouseX, MouseY;
	int	MouseSensitivityX, MouseSensitivityY;
	int	LastDButton, LastUButton;
	int	LastButtonStatus;

};





class TimerDriver
{
public:
	TimerDriver();
	~TimerDriver();
	UINT get();

private:
	UINT	offset, hioffset;

};


class Timer
{
public:
	Timer() { Reset(); };

	UINT Start();
	UINT Stop();
	UINT Reset();
	UINT Get();

private:
	UINT	started, histarted;
	UINT	stopped, histopped;
	BOOL	running;
};


