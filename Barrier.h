#pragma once
#include "Rect.h"
#include "Vector2.h"

class CB
{
	Vector2 pos;
	CRect m_Rect;
public:
	void SetRect(int x, int y, int w, int h);	
	CRect* GetRect();
	void DoCollision(CRect* r, int dir);	
	void DoCollision_left(CRect* r);
	void DoCollision_right(CRect* r);
	void DoCollision_top(CRect* r);
	void DoCollision_bottom(CRect* r);
};