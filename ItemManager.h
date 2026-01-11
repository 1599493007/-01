#pragma once
#include <vector>

class CItem;
class CHero;

class CIM
{
	std::vector<CItem*> itemVt;
	int curPos = 0;

	static CIM* p;
	CIM();
	CIM(const CIM& that);
public:
	static CIM* GetIM();

	void AddItem(CItem* item);
	int GetSize();
	void ReIndex();
	CItem* GetCurItem();
	CItem* GetItem(int i);
	bool isDetected(CHero* hero);

	void Run();
	void ClearItems();
};