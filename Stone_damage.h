#pragma once
#include "ActionWeapon.h"
class CAni;
class CEnemy1;
class CStone_damage : public CAct
{
	CAni* m_Ani;	
	int m_ALen;	
	int m_curA;	

public:
	CStone_damage();
	~CStone_damage();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};