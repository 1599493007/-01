#include "kirby_flip.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "EnemyManager.h"
#include "EWManager.h"

CKirby_flip::CKirby_flip()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_flip::~CKirby_flip()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_flip::Init()
{
	m_curA = 0;
	if (m_Ani)
		return;
	m_ALen = 4;
	m_Ani = new CAni[m_ALen];
	for (int i = 0; i < m_ALen; ++i)
		m_Ani[i].Init();
	COutput* op = COutput::GetOP();
	char str1[128];
	char str2[128];

	sprintf_s(str1, 128, "pic\\kirby\\kirby_run\\run_07.bmp");
	sprintf_s(str2, 128, "kirby_run7");
	op->AddBmpAndMirror(str1, str2);
	op->AddBmpAndMirror("pic\\kirby\\kirby_walk\\tx.bmp", "walk_tx");

	op->AddPic("kirby_run7", "kirby_flip", 0, 0, 88, 80, 0x00FF00);
	op->AddPic("-kirby_run7", "-kirby_flip", 0, 0, 88, 80, 0x00FF00);
	m_Ani[0].AddFrame("kirby_flip", -6, -39, 10);
	m_Ani[1].AddFrame("-kirby_flip", -6, -39, 10);

	op->AddPic("walk_tx", "walk_tx", 0, 0, 102, 87, 0x00FF00);
	op->AddPic("-walk_tx", "-walk_tx", 0, 0, 102, 87, 0x00FF00);
}

void CKirby_flip::Run()
{
	CGameInput* gi = CGameInput::GetGI();
	COutput* op = COutput::GetOP();
	SX* sx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CBM* bm = CBM::GetBM();

	if (sx->dir == DIR_RIGHT)
		m_curA = 1;
	else if (sx->dir == DIR_LEFT)
		m_curA = 0;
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

	if (gi->GetKeyState(_GI_K_A) == _KS_DC)
	{
		sx->dir = DIR_LEFT;
	}
	else if (gi->GetKeyState(_GI_K_D) == _KS_DC)
	{
		sx->dir = DIR_RIGHT;
	}
	else if (gi->GetKeyState(_GI_K_A) == _KS_UC)
	{
		if (gi->GetKeyState(_GI_K_D) == _KS_DH)
		{
			sx->dir = DIR_RIGHT;
		}
	}
	else if (gi->GetKeyState(_GI_K_D) == _KS_UC)
	{
		if (gi->GetKeyState(_GI_K_A) == _KS_DH)
		{
			sx->dir = DIR_LEFT;
		}
	}
	else if (gi->GetKeyDown(_GI_K_A) == 0 && gi->GetKeyDown(_GI_K_D) == 0)
	{
		sx->dir = DIR_IDLE;
	}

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
	if (sx->curSpeed.x == 0)
	{
		m_tag->SetNextAct("kirby_walk");
		m_Ani[m_curA].RePlay();
	}

	r->Update();
	if (bm->isCollision(r, sx->face))
	{
		sx->curSpeed.x = 0;
	}

	sx->pos.y += 1;
	r->Update();
	if (bm->isCollision(r, DIR_DOWN))
	{
		sx->state = DIR_IDLE;
	}
	else
	{
		sx->state = DIR_DOWN;
		m_tag->SetNextAct("kirby_down");
		m_Ani[m_curA].RePlay();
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

void CKirby_flip::End()
{
}

void CKirby_flip::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_flip::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
