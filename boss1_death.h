#pragma once
#include "ActionEnemy.h"
class CAni;
class CBoss1;
class CBoss1_death : public CAct
{
	CAni* m_Ani;
	int m_ALen;	
	int m_curA;	

	int count;
public:
	CBoss1_death();
	~CBoss1_death();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};