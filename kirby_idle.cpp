#include "kirby_idle.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "ItemManager.h"
#include "EnemyManager.h"
#include "EWManager.h"
#include "Item.h"


CKirby_idle::CKirby_idle()
{
	m_Ani = 0;
	m_ALen = 0;
}

CKirby_idle::~CKirby_idle()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_idle::Init()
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

	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_idle\\idle_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_idle%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_idle0", "kirby_idle0", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("kirby_idle1", "kirby_idle1", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("-kirby_idle0", "-kirby_idle0", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("-kirby_idle1", "-kirby_idle1", 0, 0, 80, 72, 0x00FF00);

	m_Ani[0].AddFrame("kirby_idle0", 0, -35, 15);
	m_Ani[0].AddFrame("kirby_idle1", 0, -35, 4);
	m_Ani[1].AddFrame("-kirby_idle0", 0, -35, 15);
	m_Ani[1].AddFrame("-kirby_idle1", 0, -35, 4);
	
}

void CKirby_idle::Run()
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

	if (gi->GetKeyDown(_GI_K_D))
	{
		sx->dir = DIR_RIGHT;
	}
	if (gi->GetKeyDown(_GI_K_A))
	{
		sx->dir = DIR_LEFT;
	}
	if (gi->GetKeyDown(_GI_K_S))
	{
		m_tag->SetNextAct("kirby_squat");
		m_Ani[m_curA].RePlay();
	}
	if (gi->GetKeyDown(_GI_K_K))
	{
		sx->state = DIR_UP;
	}
	if (gi->GetKeyDown(_GI_K_J))
	{
		// 根据当前能力触发不同攻击
		if (sx->ability == ABILITY_CUTTER)
		{
			// 如果有飞镖能力，发射飞镖
			m_tag->SetNextAct("kirby_cutter_attack");
			m_Ani[m_curA].RePlay();
		}
		else
		{
			// 如果没有能力，执行吸收
			m_tag->SetNextAct("kirby_absorb");
			m_Ani[m_curA].RePlay();
		}
	}

	if (sx->dir == DIR_RIGHT && sx->state == DIR_IDLE)
	{
		m_tag->SetNextAct("kirby_walk");
		m_Ani[m_curA].RePlay();
	}
	if (sx->dir == DIR_LEFT && sx->state == DIR_IDLE)
	{
		m_tag->SetNextAct("kirby_walk");
		m_Ani[m_curA].RePlay();
	}
	if (sx->state == DIR_UP)	
	{
		m_tag->SetNextAct("kirby_jump_up");
		m_Ani[m_curA].RePlay();
	}
	if (sx->dir == DIR_IDLE && sx->state == DIR_IDLE)
	{
		sx->curSpeed.x = 0;
		sx->curSpeed.y = sx->maxSpeed.y;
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

	CKJ* kj = CKJ::GetKJ();
	CIM* im = CIM::GetIM();
	int size = im->GetSize();
	im->ReIndex();
	bool nearPortal = false;
	for (int i = 0; i < size; ++i)
	{
		CItem* item = im->GetCurItem();
		if(item && item->GetRect()->isDetected(m_tag->GetRect()))
		{
			nearPortal = true;
			if(gi->GetKeyDown(_GI_K_W))
				kj->SetNextScene(item->GetNextScene());
		}
	}

	if (!nearPortal && gi->GetKeyState(_GI_K_W) == _KS_DH)
	{
		m_tag->SetNextAct("kirby_airstart");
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

void CKirby_idle::End()
{
}

void CKirby_idle::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_idle::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}

