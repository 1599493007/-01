#pragma once
#include "ActionEnemy.h"
class CAni;
class CBoss1;
class CBoss1_damage : public CAct
{
	CAni* m_Ani;
	int m_ALen;	
	int m_curA;	

public:
	CBoss1_damage();
	~CBoss1_damage();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};