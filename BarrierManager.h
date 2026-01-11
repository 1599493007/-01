#pragma once
#include <vector>

class CRect;
class CB;

class CBM
{
	std::vector<CB*> barVt;
	int curPos = 0;

	static CBM* p;
	CBM();
	CBM(const CBM& that);
public:
	static CBM* GetBM();

	void AddBar(CB* bar);
	int GetSize();
	void ReIndex();
	CB* GetCurBar();
	bool isCollision(CRect* r, int dir);
	bool isCollision_left(CRect* r);
	bool isCollision_right(CRect* r);
	bool isCollision_top(CRect* r);
	bool isCollision_bottom(CRect* r);
	void ClearBars();
};