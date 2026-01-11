#include "kirby_big_down.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "HWManager.h"
#include "Star.h"
#include "EnemyManager.h"
#include "EWManager.h"


CKirby_bigdown::CKirby_bigdown()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_bigdown::~CKirby_bigdown()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_bigdown::Init()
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

	for (int i = 2; i < 6; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby_big\\kirby_bigjump\\bigjump_0%d.bmp", i);
		sprintf_s(str2, 128, "bigjump%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("bigjump2", "bigjump2", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("bigjump3", "bigjump3", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigjump4", "bigjump4", 0, 0, 104, 92, 0x00FF00);
	op->AddPic("bigjump5", "bigjump5", 0, 0, 100, 92, 0x00FF00);

	op->AddPic("-bigjump2", "-bigjump2", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("-bigjump3", "-bigjump3", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("-bigjump4", "-bigjump4", 0, 0, 104, 92, 0x00FF00);
	op->AddPic("-bigjump5", "-bigjump5", 0, 0, 100, 92, 0x00FF00);

	m_Ani[0].AddFrame("bigjump2", 4, -60, 4);
	m_Ani[0].AddFrame("bigjump3", 4, -58, 4);
	m_Ani[0].AddFrame("bigjump4", 4, -54, 2);
	m_Ani[0].AddFrame("bigjump5", 2, -50, 2);

	m_Ani[1].AddFrame("-bigjump2", -4, -60, 4);
	m_Ani[1].AddFrame("-bigjump3", -4, -58, 4);
	m_Ani[1].AddFrame("-bigjump4", -4, -54, 2);
	m_Ani[1].AddFrame("-bigjump5", -2, -50, 2);

	m_Ani[0].RePlay();
	m_Ani[1].RePlay();
	m_Ani[0].SetLoopFrame(3);
	m_Ani[1].SetLoopFrame(3);
}

void CKirby_bigdown::Run()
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
		m_Ani[m_curA].RePlay();

	r->SetTag(&sx->pos.x, &sx->pos.y);	
	r->SetRect(0, -42, 100, 88);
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
	if (gi->GetKeyDown(_GI_K_J))
	{
		m_tag->SetNextAct("kirby_spit");
		m_Ani[m_curA].RePlay();

		CHWManager* hbm = CHWManager::GetHWManager();
		CWeapon* star = new CStar;
		BSX* ssx = star->GetSX();
		ssx->pos = sx->pos;
		star->Init();
		if (sx->face == RIGHT)
			ssx->pos.x += 50;
		else
			ssx->pos.x -= 50;
		hbm->AddWeapon(star);
	}

	if (sx->dir == DIR_RIGHT)
	{
		sx->curSpeed.x += sx->a * CKJ::GetKJ()->GetDeltaTime() * sx->big;
		if (sx->curSpeed.x >= sx->maxSpeed.x * sx->big)
			sx->curSpeed.x = sx->maxSpeed.x * sx->big;
		sx->pos.x += sx->curSpeed.x;
		if (sx->curSpeed.x > 0)
		{
			sx->face = RIGHT;
		}
	}
	if (sx->dir == DIR_LEFT)
	{
		sx->curSpeed.x -= sx->a * CKJ::GetKJ()->GetDeltaTime() * sx->big;
		if (sx->curSpeed.x <= -sx->maxSpeed.x * sx->big)
			sx->curSpeed.x = -sx->maxSpeed.x * sx->big;
		sx->pos.x += sx->curSpeed.x;
		if (sx->curSpeed.x < 0)
		{
			sx->face = LEFT;
		}
	}
	if (sx->dir == DIR_IDLE)
	{
		sx->curSpeed -= sx->a * CKJ::GetKJ()->GetDeltaTime();
		if (sx->curSpeed.x <= 0)
			sx->curSpeed.x = 0;

		if (sx->face == RIGHT)
			sx->pos.x += sx->curSpeed.x;
		else if (sx->face == LEFT)
			sx->pos.x -= sx->curSpeed.x;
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
	if (bm->isCollision(r, sx->face))
	{
		sx->curSpeed.x = 0;
	}

	sx->curSpeed.y += sx->g * CKJ::GetKJ()->GetDeltaTime();
	if (sx->curSpeed.y >= sx->maxSpeed.y)
		sx->curSpeed.y = sx->maxSpeed.y;
	sx->pos.y += sx->curSpeed.y;

	r->Update();
	if (bm->isCollision(r, DIR_DOWN))
	{
		sx->state = DIR_IDLE;
		m_tag->SetNextAct("kirbybig_downend");
		m_Ani[m_curA].RePlay();
	}

	CEM* em = CEM::GetEM();
	if (em->isDetected(r))
	{
		sx->hp -= 1;
		SetNext("kirby_damage");
		m_Ani[m_curA].RePlay();
	}

	CEWManager* ebm = CEWManager::GetEWManager();
	if (ebm->isDetected(r))
	{
		sx->hp -= 1;
		SetNext("kirby_damage");
		m_Ani[m_curA].RePlay();
	}
}

void CKirby_bigdown::End()
{
}

void CKirby_bigdown::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_bigdown::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
