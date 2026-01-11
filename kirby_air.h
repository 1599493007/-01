#pragma once
#include "Action.h"
class CAni;
class CHero;
class CKirby_air : public CAct
{
	CAni* m_Ani;	
	int m_ALen;	
	int m_curA;	

public:
	CKirby_air();
	~CKirby_air();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};