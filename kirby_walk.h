#pragma once
#include "Action.h"
class CAni;
class CHero;
class CKirby_walk : public CAct
{
	CAni* m_Ani;	
	int m_ALen;	
	int m_curA;	

	int first;
	int second;
public:
	CKirby_walk();
	~CKirby_walk();
	virtual void Init();
	virtual void Run();
	virtual void End();
	virtual void SetNext(const char* key);
	virtual FRAME* GetFrame();
};