#include "kirby_airstart.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"

CKirby_airstart::CKirby_airstart()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_airstart::~CKirby_airstart()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_airstart::Init()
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

	for (int i = 0; i < 5; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_fly\\fly_0%d.bmp", i);
		sprintf_s(str2, 128, "fly%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("fly0", "fly0", 0, 0, 88, 72, 0x00FF00);
	op->AddPic("fly1", "fly1", 0, 0, 88, 64, 0x00FF00);
	op->AddPic("fly2", "fly2", 0, 0, 88, 93, 0x00FF00);
	op->AddPic("fly3", "fly3", 0, 0, 88, 97, 0x00FF00);
	op->AddPic("fly4", "fly4", 0, 0, 88, 101, 0x00FF00);

	op->AddPic("-fly0", "-fly0", 0, 0, 88, 72, 0x00FF00);
	op->AddPic("-fly1", "-fly1", 0, 0, 88, 64, 0x00FF00);
	op->AddPic("-fly2", "-fly2", 0, 0, 88, 93, 0x00FF00);
	op->AddPic("-fly3", "-fly3", 0, 0, 88, 97, 0x00FF00);
	op->AddPic("-fly4", "-fly4", 0, 0, 88, 101, 0x00FF00);

	m_Ani[0].AddFrame("fly0", 0, -35, 1);
	m_Ani[0].AddFrame("fly1", 4, -31, 1);
	m_Ani[0].AddFrame("fly2", 4, -46, 1);
	m_Ani[0].AddFrame("fly3", 0, -48, 1);
	m_Ani[0].AddFrame("fly4", -4, -50, 1);

	m_Ani[1].AddFrame("-fly0", 0, -35, 1);
	m_Ani[1].AddFrame("-fly1", -4, -31, 1);
	m_Ani[1].AddFrame("-fly2", -4, -46, 1);
	m_Ani[1].AddFrame("-fly3", 0, -48, 1);
	m_Ani[1].AddFrame("-fly4", 4, -50, 1);

	m_Ani[0].RePlay();
	m_Ani[1].RePlay();
}

void CKirby_airstart::Run()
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
		m_tag->SetNextAct("kirby_air");
		m_Ani[m_curA].RePlay();
	}

	r->SetTag(&sx->pos.x, &sx->pos.y);	
	r->SetRect(0, -36, 80, 75);
	r->Update();

	if (gi->GetKeyDown(_GI_K_D))
	{
		sx->dir = DIR_RIGHT;
	}
	else if (gi->GetKeyDown(_GI_K_D) == false)
	{
		sx->dir = DIR_IDLE;
	}
	if (gi->GetKeyDown(_GI_K_A))
	{
		sx->dir = DIR_LEFT;
	}
	else if (gi->GetKeyDown(_GI_K_A) == false)
	{
		sx->dir = DIR_IDLE;
	}
	if (sx->dir == DIR_RIGHT)
		m_curA = 0;
	else if (sx->dir == DIR_LEFT)
		m_curA = 1;
	else if (sx->face == RIGHT)
		m_curA = 0;
	else if (sx->face == LEFT)
		m_curA = 1;

	r->Update();
	if (bm->isCollision(r, sx->dir))
	{
		sx->curSpeed.x = 0;
		sx->dir = 5;
	}


	sx->pos.y -= 5;
	sx->pos.x += sx->curSpeed.x;

	r->Update();
	if (bm->isCollision(r, DIR_UP))
	{
		sx->state = DIR_IDLE;
		m_tag->SetNextAct("kirby_idle");
		m_Ani[m_curA].RePlay();
	}
}

void CKirby_airstart::End()
{
}

void CKirby_airstart::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_airstart::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
