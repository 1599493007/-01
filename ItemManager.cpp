#include "ItemManager.h"
#include "Item.h"
#include "Hero.h"

CIM* CIM::p;
CIM::CIM()
{
}

CIM::CIM(const CIM& that)
{
}

CIM* CIM::GetIM()
{
	if (p == 0)
		p = new CIM;
	return p;
}

void CIM::AddItem(CItem* item)
{
	if (item == 0)
		return;
	itemVt.push_back(item);
}

int CIM::GetSize()
{
	return itemVt.size();
}

void CIM::ReIndex()
{
	curPos = 0;
}

CItem* CIM::GetCurItem()
{
	int size = itemVt.size();
	if (size <= 0 || curPos >= size)
		return 0;

	CItem* p = itemVt[curPos];
	curPos += 1;
	return p;
}

CItem* CIM::GetItem(int i)
{
	return nullptr;
}

bool CIM::isDetected(CHero* hero)
{
	CRect* r1;  
	int size = itemVt.size();

	for (int i = 0; i < size; ++i)
	{
		r1 = itemVt[i]->GetRect();

		if (r1->isDetected(hero->GetRect()))
		{
			return true;
		}
	}
	return false;
}

void CIM::Run()
{
	int size = itemVt.size();
	for (int i = 0; i < size;)
	{
		if (itemVt[i]->isAct())
		{
			itemVt[i]->Run();
			++i;
		}
		else
		{
			itemVt.erase(itemVt.begin() + i);
			size -= 1;
		}
	}

}

void CIM::ClearItems()
{
	for (size_t i = 0; i < itemVt.size(); ++i)
	{
		delete itemVt[i];    
		itemVt[i] = nullptr;  
	}

	itemVt.clear();

	curPos = 0;
}
