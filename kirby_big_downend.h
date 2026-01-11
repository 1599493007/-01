#pragma once
#include "Action.h"
class CAni;
class CHero;
class CKirby_bigdownend : public CAct
{
	CAni* m_Ani;	
	int m_ALen;	
	int m_curA;
	int count;
public:
	CKirby_bigdownend();
	~CKirby_bigdownend();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};