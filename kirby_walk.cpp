#include "kirby_walk.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "KJ.h"
#include "Hero.h"
#include "BarrierManager.h"
#include "EnemyManager.h"
#include "EWManager.h"

CKirby_walk::CKirby_walk()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_walk::~CKirby_walk()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_walk::Init()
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

	for (int i = 0; i < 10; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_walk\\walk_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_walk%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_walk0", "kirby_walk0", 0, 0, 84, 76, 0x00FF00);
	op->AddPic("kirby_walk1", "kirby_walk1", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("kirby_walk2", "kirby_walk2", 0, 0, 76, 64, 0x00FF00);
	op->AddPic("kirby_walk3", "kirby_walk3", 0, 0, 68, 68, 0x00FF00);
	op->AddPic("kirby_walk4", "kirby_walk4", 0, 0, 68, 72, 0x00FF00);
	op->AddPic("kirby_walk5", "kirby_walk5", 0, 0, 84, 76, 0x00FF00);
	op->AddPic("kirby_walk6", "kirby_walk6", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("kirby_walk7", "kirby_walk7", 0, 0, 76, 64, 0x00FF00);
	op->AddPic("kirby_walk8", "kirby_walk8", 0, 0, 76, 68, 0x00FF00);
	op->AddPic("kirby_walk9", "kirby_walk9", 0, 0, 80, 72, 0x00FF00);

	op->AddPic("-kirby_walk0", "-kirby_walk0", 0, 0, 84, 76, 0x00FF00);
	op->AddPic("-kirby_walk1", "-kirby_walk1", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("-kirby_walk2", "-kirby_walk2", 0, 0, 76, 64, 0x00FF00);
	op->AddPic("-kirby_walk3", "-kirby_walk3", 0, 0, 68, 68, 0x00FF00);
	op->AddPic("-kirby_walk4", "-kirby_walk4", 0, 0, 68, 72, 0x00FF00);
	op->AddPic("-kirby_walk5", "-kirby_walk5", 0, 0, 84, 76, 0x00FF00);
	op->AddPic("-kirby_walk6", "-kirby_walk6", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("-kirby_walk7", "-kirby_walk7", 0, 0, 76, 64, 0x00FF00);
	op->AddPic("-kirby_walk8", "-kirby_walk8", 0, 0, 76, 68, 0x00FF00);
	op->AddPic("-kirby_walk9", "-kirby_walk9", 0, 0, 80, 72, 0x00FF00);

	m_Ani[0].AddFrame("kirby_walk0", -6, -37, 2);
	m_Ani[0].AddFrame("kirby_walk1", 0, -35,  2);
	m_Ani[0].AddFrame("kirby_walk2", 0, -31,  2);
	m_Ani[0].AddFrame("kirby_walk3", 0, -34,  2);
	m_Ani[0].AddFrame("kirby_walk4", 0, -35,  2);
	m_Ani[0].AddFrame("kirby_walk5", 0, -37,  2);
	m_Ani[0].AddFrame("kirby_walk6", 0, -35,  2);
	m_Ani[0].AddFrame("kirby_walk7", 0, -32,  2);
	m_Ani[0].AddFrame("kirby_walk8", 0, -34,  2);
	m_Ani[0].AddFrame("kirby_walk9", 0, -35,  2);

	m_Ani[1].AddFrame("-kirby_walk0", -6, -37, 2);
	m_Ani[1].AddFrame("-kirby_walk1", 0, -35, 2);
	m_Ani[1].AddFrame("-kirby_walk2", 0, -31, 2);
	m_Ani[1].AddFrame("-kirby_walk3", 0, -34, 2);
	m_Ani[1].AddFrame("-kirby_walk4", 0, -35, 2);
	m_Ani[1].AddFrame("-kirby_walk5", 0, -37, 2);
	m_Ani[1].AddFrame("-kirby_walk6", 0, -35, 2);
	m_Ani[1].AddFrame("-kirby_walk7", 0, -32, 2);
	m_Ani[1].AddFrame("-kirby_walk8", 0, -34, 2);
	m_Ani[1].AddFrame("-kirby_walk9", 0, -35, 2);
}

void CKirby_walk::Run()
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

	int lastDir = sx->dir;	

	if (gi->GetKeyDown(_GI_K_K))
	{
		sx->state = DIR_UP;
	}
	if (gi->GetKeyDown(_GI_K_S))
	{
		m_tag->SetNextAct("kirby_squat");
		m_Ani[m_curA].RePlay();
	}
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
	if (gi->GetKeyState(_GI_K_W) == _KS_DH)
	{
		m_tag->SetNextAct("kirby_airstart");
		m_Ani[m_curA].RePlay();
	}


	if (sx->dir == DIR_RIGHT)
	{
		sx->curSpeed.x += sx->a * CKJ::GetKJ()->GetDeltaTime();
		if (sx->curSpeed.x >= sx->maxSpeed.x)
			sx->curSpeed.x = sx->maxSpeed.x;
		sx->pos.x += sx->curSpeed.x;
		if (sx->curSpeed.x > 0)
		{
			sx->face = RIGHT;
		}
	}
	if (sx->dir == DIR_LEFT)
	{
		sx->curSpeed.x -= sx->a * CKJ::GetKJ()->GetDeltaTime();
		if (sx->curSpeed.x <= -sx->maxSpeed.x)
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
		if (sx->curSpeed.x == 0)
		{
			m_tag->SetNextAct("kirby_idle");
			m_Ani[m_curA].RePlay();
		}
	}
	if (lastDir - sx->dir > 1 || lastDir - sx->dir < -1)
	{
		m_tag->SetNextAct("kirby_flip");
		m_Ani[m_curA].RePlay();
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
		m_tag->SetNextAct("kirby_jump_up");
		m_Ani[m_curA].RePlay();
	}
	if (sx->state == DIR_IDLE)
	{
		sx->curSpeed.y = sx->maxSpeed.y;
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
		sx->curSpeed.y = 0;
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

void CKirby_walk::End()
{
}

void CKirby_walk::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_walk::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
