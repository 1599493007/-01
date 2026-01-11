#include "kirby_air.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "KJ.h"
#include "Hero.h"
#include "BarrierManager.h"
#include "HWManager.h"
#include "Weapon.h"
#include "Air.h"
#include "EnemyManager.h"
#include "EWManager.h"

CKirby_air::CKirby_air()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_air::~CKirby_air()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_air::Init()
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

	for (int i = 5; i < 11; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_fly\\fly_0%d.bmp", i);
		sprintf_s(str2, 128, "fly%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("fly5", "fly5", 0, 0, 96, 100, 0x00FF00);
	op->AddPic("fly6", "fly6", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("fly7", "fly7", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("fly8", "fly8", 0, 0, 100, 96, 0x00FF00);
	op->AddPic("fly9", "fly9", 0, 0, 104, 96, 0x00FF00);
	op->AddPic("fly10", "fly10", 0, 0, 96, 96, 0x00FF00);

	op->AddPic("-fly5", "-fly5", 0, 0, 96, 100, 0x00FF00);
	op->AddPic("-fly6", "-fly6", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("-fly7", "-fly7", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("-fly8", "-fly8", 0, 0, 100, 96, 0x00FF00);
	op->AddPic("-fly9", "-fly9", 0, 0, 104, 96, 0x00FF00);
	op->AddPic("-fly10", "-fly10", 0, 0, 96, 96, 0x00FF00);

	m_Ani[0].AddFrame("fly5", -2, -49, 4);
	m_Ani[0].AddFrame("fly6", -2, -47, 4);
	m_Ani[0].AddFrame("fly7", -1, -47, 4);
	m_Ani[0].AddFrame("fly8", -4, -47, 4);
	m_Ani[0].AddFrame("fly9", -6, -47, 4);
	m_Ani[0].AddFrame("fly10", -2, -47, 4);

	m_Ani[1].AddFrame("-fly5", 2, -49, 4);
	m_Ani[1].AddFrame("-fly6", 2, -47, 4);
	m_Ani[1].AddFrame("-fly7", 1, -47, 4);
	m_Ani[1].AddFrame("-fly8", 4, -47, 4);
	m_Ani[1].AddFrame("-fly9", 6, -47, 4);
	m_Ani[1].AddFrame("-fly10", 2, -47, 4);
}

void CKirby_air::Run()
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
		m_Ani[m_curA].RePlay();
	}

	r->SetTag(&sx->pos.x, &sx->pos.y);	
	r->SetRect(0, -36, 80, 75);
	r->Update();

	if (gi->GetKeyDown(_GI_K_K) || gi->GetKeyDown(_GI_K_W))
	{
		sx->state = DIR_UP;
	}
	else if (gi->GetKeyDown(_GI_K_K) == false || gi->GetKeyDown(_GI_K_W) == false)
	{
		sx->state = DIR_DOWN;
	}
	if (gi->GetKeyDown(_GI_K_D))
	{
		sx->dir = DIR_RIGHT;
	}
	else if (gi->GetKeyState(_GI_K_D) == _KS_UC)
	{
		sx->dir = DIR_IDLE;
	}
	if (gi->GetKeyDown(_GI_K_A))
	{
		sx->dir = DIR_LEFT;
	}
	else if (gi->GetKeyState(_GI_K_A) == _KS_UC)
	{
		sx->dir = DIR_IDLE;
	}


	if (sx->dir == DIR_RIGHT)
	{
		sx->curSpeed.x = sx->maxSpeed.x;
		sx->pos.x += sx->curSpeed.x;
		if (sx->curSpeed.x > 0)
		{
			sx->face = RIGHT;
		}
	}
	if (sx->dir == DIR_LEFT)
	{
		sx->curSpeed.x = -sx->maxSpeed.x;
		sx->pos.x += sx->curSpeed.x;
		if (sx->curSpeed.x < 0)
		{
			sx->face = LEFT;
		}
	}
	if (sx->dir == DIR_IDLE)
	{
		if (sx->face == RIGHT)
		{
			sx->curSpeed -= sx->a * CKJ::GetKJ()->GetDeltaTime();
			if (sx->curSpeed.x <= 0)
				sx->curSpeed.x = 0;
			sx->pos.x += sx->curSpeed.x;
		}
		else if (sx->face == LEFT)
		{
			sx->curSpeed += sx->a * CKJ::GetKJ()->GetDeltaTime();
			if (sx->curSpeed.x >= 0)
				sx->curSpeed.x = 0;
			sx->pos.x += sx->curSpeed.x;
		}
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

	if (sx->state == DIR_UP)
	{
		sx->curSpeed.y = -sx->maxSpeed.y * sx->big;
		sx->pos.y += sx->curSpeed.y;
		r->Update();
		if (bm->isCollision(r, DIR_UP))
		{
			sx->state = DIR_IDLE;
		}
	}

	else if (sx->state == DIR_DOWN)
	{
		sx->curSpeed.y = sx->maxSpeed.y * sx->big * sx->big;
		sx->pos.y += sx->curSpeed.y;
		r->Update();
		if (bm->isCollision(r, DIR_DOWN))
		{
			sx->state = DIR_IDLE;
		}
	}

	if (gi->GetKeyDown(_GI_K_J))
	{
		m_tag->SetNextAct("kirby_airend");
		m_Ani[m_curA].RePlay();

		sx->curSpeed.y = 0;

		CHWManager* hbm = CHWManager::GetHWManager();
		CWeapon* air = new CAir;
		BSX* asx = air->GetSX();
		asx->pos = sx->pos;
		air->Init();
		hbm->AddWeapon(air);
	}

	CEM* em = CEM::GetEM();
	if (sx->invincibleFrames <= 0 && em->isDetected(r))
	{
		sx->hp -= 1;
		sx->invincibleFrames = 60;
		SetNext("kirby_damage");
		m_Ani[m_curA].RePlay();
	}

	CEWManager* ebm = CEWManager::GetEWManager();
	if (sx->invincibleFrames <= 0 && ebm->isDetected(r))
	{
		sx->hp -= 1;
		sx->invincibleFrames = 60;
		SetNext("kirby_damage");
		m_Ani[m_curA].RePlay();
	}
}

void CKirby_air::End()
{
}

void CKirby_air::SetNext(const char* key)
{
    m_tag->SetNextAct(key);
}

FRAME* CKirby_air::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
