#include "kirby_airend.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "KJ.h"
#include "Hero.h"
#include "BarrierManager.h"

CKirby_airend::CKirby_airend()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_airend::~CKirby_airend()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_airend::Init()
{
	m_curA = 0;
	if (m_Ani)
		return;
	m_ALen = 2;
	m_Ani = new CAni[m_ALen];
	for (int i = 0; i < m_ALen; ++i)
		m_Ani[i].Init();
	COutput* op = COutput::GetOP();
	char str1[128];
	char str2[128];

	for (int i = 14; i < 16; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_fly\\fly_0%d.bmp", i);
		sprintf_s(str2, 128, "fly%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("fly14", "fly14", 0, 0, 88, 97, 0x00FF00);
	op->AddPic("fly15", "fly15", 0, 0, 88, 93, 0x00FF00);

	op->AddPic("-fly14", "-fly14", 0, 0, 88, 97, 0x00FF00);
	op->AddPic("-fly15", "-fly15", 0, 0, 88, 93, 0x00FF00);

	m_Ani[0].AddFrame("fly14", -10, -48, 2);
	m_Ani[0].AddFrame("fly15", -6, -46, 2);
	
	m_Ani[1].AddFrame("-fly14", 10, -48, 2);
	m_Ani[1].AddFrame("-fly15", 6, -46, 2);

	m_Ani[0].RePlay();
	m_Ani[1].RePlay();
}

void CKirby_airend::Run()
{
	CGameInput* gi = CGameInput::GetGI();
	COutput* op = COutput::GetOP();
	SX* sx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CBM* bm = CBM::GetBM();

	if (sx->dir == DIR_RIGHT)
		m_curA = 0;
	else if (sx->dir == DIR_LEFT)
		m_curA = 1;
	else if (sx->face == RIGHT)
		m_curA = 0;
	else if (sx->face == LEFT)
		m_curA = 1;
	m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y);
	m_Ani[m_curA].Run();

	if (m_Ani[m_curA].GetState() == A_STOP)
	{
		if (sx->state == DIR_DOWN || sx->state == DIR_UP)
			m_tag->SetNextAct("kirby_down");
		else
			m_tag->SetNextAct("kirby_idle");
		m_Ani[m_curA].RePlay();
	}

	r->SetTag(&sx->pos.x, &sx->pos.y);	
	r->SetRect(0, -36, 80, 75);
	r->Update();

	r->Update();
	if (bm->isCollision(r, sx->dir))
	{
		sx->curSpeed.x = 0;
		sx->dir = 5;
	}
	r->Update();
	if (bm->isCollision(r, DIR_DOWN))
	{
		sx->state = DIR_IDLE;
	}
	else
	{
		sx->state = DIR_DOWN;
	}
}

void CKirby_airend::End()
{
}

void CKirby_airend::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_airend::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
