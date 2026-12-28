
struct Bound
{
	int	LB, RB, TB, BB;

	Bound() {};
	inline Bound(int iLB, int iRB, int iTB, int iBB);
};




inline Bound::Bound(int iLB, int iRB, int iTB, int iBB)
{
	LB=iLB;
	RB=iRB;
	TB=iTB;
	BB=iBB;
}


class BoundStack
{
public:

	Bound	*Bounds;
	int		BoundSP;
	int		Depth;
	SPoint	ScreenStart;

	BoundStack(int bdepth);
	~BoundStack();

	inline int IncSP(void);
	inline int DecSP(void);
	inline BOOL Empty();
	inline void Push (Bound& bound);
	inline Bound& Pop(void);
	void Join(BoundStack& first, BoundStack& second);
	inline void SetBounds(int);

};

inline int BoundStack::IncSP(void)
{
	BoundSP++;
	if(BoundSP > Depth)
		Error(errBSOverflow, EMARK);
	return BoundSP;
}

inline int BoundStack::DecSP(void)
{
	BoundSP--;
	if(BoundSP < 0)
		Error(errBSUnderflow, EMARK);
	return BoundSP;
}

inline BOOL BoundStack::Empty()
{
	return BoundSP ? FALSE : TRUE;
}

inline void BoundStack::Push (Bound& bound)
{
	Bounds[BoundSP] = bound;
	IncSP();
}

inline Bound& BoundStack::Pop(void)
{
	DecSP();
	return Bounds[BoundSP];
}

inline void BoundStack::SetBounds(int sp)
{
	 TopBound	=   Bounds[sp].TB - ScreenStart.y;
	 BottomBound =  Bounds[sp].BB - ScreenStart.y;
	 LeftBound	=   Bounds[sp].LB - ScreenStart.x;
	 RightBound	=   Bounds[sp].RB - ScreenStart.x;

}

