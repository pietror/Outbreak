

class Profiler
{

public:

	Profiler(char *fName);
	~Profiler();

	void mark(char *text);
	void mark(char *text, Event& Event);
	void mark(char *text, UINT num);
	void mark(char *text, UINT num, char *txt1);
	void mark(char *text, int num1, int num2);
	void mark(char *text, int num1, int num2, int num3);
	void mark(char *text, int num1, int num2, int num3, int num4);
	void mark(char *text, SPoint point);
	void mark(char *text, WPoint point);
	void mark(char *text, Bound bound);
	void mark(char *text, SRect r);
	void mark(char *text, BOOL yn);
	void DumpWorldMap();


private:

	void skip();

	Timer	timer;
	UINT	accumulated;
	UINT	diff;
	int		fHandle;
	static	int ProfilerInitialized;
};


