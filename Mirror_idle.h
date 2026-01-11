#pragma once
#include "ActionItem.h"
class CAni;
class CMirror;
class CMirror_idle : public CAct
{
	CAni* m_Ani;	
	int m_ALen;	
	int m_curA;	

public:
	CMirror_idle();
	~CMirror_idle();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};