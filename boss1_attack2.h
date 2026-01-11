#pragma once
#include "ActionEnemy.h"
class CAni;
class CBoss1;
class CBoss1_attack2 : public CAct
{
	CAni* m_Ani;
	int m_ALen;	
	int m_curA;	

	int count;
	bool m_bHasEnemyInField;
public:
	CBoss1_attack2();
	~CBoss1_attack2();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};