#pragma once
#include "Action.h"
class CAni;
class CHero;
class CKirby_jumpup : public CAct
{
	CAni* m_Ani;	
	int m_ALen;	
	int m_curA;	

public:
	CKirby_jumpup();
	~CKirby_jumpup();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};