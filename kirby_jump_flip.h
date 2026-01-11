#pragma once
#include "Action.h"
class CAni;
class CHero;
class CKirby_jumpflip : public CAct
{
	CAni* m_Ani;	
	int m_ALen;	
	int m_curA;
public:
	CKirby_jumpflip();
	~CKirby_jumpflip();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};