#pragma once
#include "ActionWeapon.h"
class CAni;
class CEnemy1;
class CStone_move : public CAct
{
	CAni* m_Ani;	
	int m_ALen;	
	int m_curA;	

public:
	CStone_move();
	~CStone_move();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};