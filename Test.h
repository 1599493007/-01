#pragma once
#include "Scene.h"
#include "Animation.h"
class CTest : public CScene
{
	CAni* m_Ani;
	int m_AMax;
	int m_curA;
	int m_curF1;
	int m_curF2;
	bool m_play;
	int m_speed;
	int m_curS;
	int x;
	int y;
public:
	void Init();
	void Run();
	void End();
};