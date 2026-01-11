#include "BarrierManager.h"
#include "Barrier.h"

CBM* CBM::p;
CBM::CBM()
{
}

CBM::CBM(const CBM& that)
{
}

CBM* CBM::GetBM()
{
	if (p == 0)
		p = new CBM;
	return p;
}

void CBM::AddBar(CB* bar)
{
	if (bar == 0)
		return;
	barVt.push_back(bar);
}

bool CBM::isCollision(CRect* r, int dir)
{
    CRect* r1;  
    int size = barVt.size();

    for (int i = 0; i < size; ++i)
    {
        r1 = barVt[i]->GetRect();

        if (r1->isDetected(r))
        {
            barVt[i]->DoCollision(r, dir);
            return true;
        }
    }
    return false;
}

bool CBM::isCollision_left(CRect* r)
{
    CRect* r1;  
    int size = barVt.size();

    for (int i = 0; i < size; ++i)
    {
        r1 = barVt[i]->GetRect();

        if (r1->isDetected_left(r))
        {
            barVt[i]->DoCollision_left(r);
            return true;
        }
    }
    return false;
}

bool CBM::isCollision_right(CRect* r)
{
    CRect* r1;  
    int size = barVt.size();

    for (int i = 0; i < size; ++i)
    {
        r1 = barVt[i]->GetRect();

        if (r1->isDetected_right(r))
        {
            barVt[i]->DoCollision_right(r);
            return true;
        }
    }
    return false;
}

bool CBM::isCollision_top(CRect* r)
{
    CRect* r1;  
    int size = barVt.size();

    for (int i = 0; i < size; ++i)
    {
        r1 = barVt[i]->GetRect();

        if (r1->isDetected_top(r))
        {
            barVt[i]->DoCollision_top(r);
            return true;
        }
    }
    return false;
}

bool CBM::isCollision_bottom(CRect* r)
{
    CRect* r1;  
    int size = barVt.size();

    for (int i = 0; i < size; ++i)
    {
        r1 = barVt[i]->GetRect();

        if (r1->isDetected_bottom(r))
        {
            barVt[i]->DoCollision_bottom(r);
            return true;
        }
    }
    return false;
}

void CBM::ClearBars()
{
    for (size_t i = 0; i < barVt.size(); ++i)
    {
        delete barVt[i];    
        barVt[i] = nullptr;  
    }

    barVt.clear();

    curPos = 0;
}


int CBM::GetSize()
{
	return barVt.size();
}

void CBM::ReIndex()
{
    curPos = 0;
}

CB* CBM::GetCurBar()
{
    int size = barVt.size();
    if (size <= 0 || curPos >= size)
        return 0;

    CB* p = barVt[curPos];
    curPos += 1;
    return p;
}
