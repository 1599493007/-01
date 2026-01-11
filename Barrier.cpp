#include "Barrier.h"

void CB::SetRect(int x, int y, int w, int h)
{
    m_Rect.SetRect(x, y, w, h);
    pos.x = m_Rect.GetX();
    pos.y = m_Rect.GetY();
}

CRect* CB::GetRect()
{
    return &m_Rect;
}

void CB::DoCollision(CRect* r, int dir)
{
    m_Rect.SetLeft(pos.x);
    m_Rect.SetTop(pos.y);
    m_Rect.Update();

	if (dir == 4)	
	{
		r->SetLeft(m_Rect.GetX() + m_Rect.rw / 2 + 1);	
	}
	else if (dir == 6)
	{
		r->SetRight(m_Rect.GetX() - m_Rect.rw / 2 - 1);
	}
	else if (dir == 8)
	{
		r->SetTop(m_Rect.GetY() + m_Rect.rh / 2 + 1);	
	}
	else if (dir == 2)
	{
		r->SetBottom(m_Rect.GetY() - m_Rect.rh / 2 - 1);
	}
}

void CB::DoCollision_left(CRect* r)
{
	m_Rect.SetLeft(pos.x);
	m_Rect.SetTop(pos.y);
	m_Rect.Update();
	r->SetRight(m_Rect.left);
}

void CB::DoCollision_right(CRect* r)
{
	m_Rect.SetLeft(pos.x);
	m_Rect.SetTop(pos.y);
	m_Rect.Update();
	r->SetLeft(m_Rect.right);
}

void CB::DoCollision_top(CRect* r)
{
	m_Rect.SetLeft(pos.x);
	m_Rect.SetTop(pos.y);
	m_Rect.Update();
	r->SetBottom(m_Rect.top);
}

void CB::DoCollision_bottom(CRect* r)
{
	m_Rect.SetLeft(pos.x);
	m_Rect.SetTop(pos.y);
	m_Rect.Update();
	r->SetTop(m_Rect.bottom);
}
