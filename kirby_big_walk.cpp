#include "kirby_big_walk.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "KJ.h"
#include "Hero.h"
#include "BarrierManager.h"
#include "EnemyManager.h"
#include "EWManager.h"

CKirby_bigwalk::CKirby_bigwalk()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_bigwalk::~CKirby_bigwalk()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_bigwalk::Init()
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

	for (int i = 0; i < 13; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby_big\\kirby_bigwalk\\bigwalk_0%d.bmp", i);
		sprintf_s(str2, 128, "bigwalk%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("bigwalk0", "bigwalk0", 0, 0, 92, 96, 0x00FF00);
	op->AddPic("bigwalk1", "bigwalk1", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("bigwalk2", "bigwalk2", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk3", "bigwalk3", 0, 0, 92, 92, 0x00FF00);
	op->AddPic("bigwalk4", "bigwalk4", 0, 0, 92, 88, 0x00FF00);
	op->AddPic("bigwalk5", "bigwalk5", 0, 0, 96, 84, 0x00FF00);
	op->AddPic("bigwalk6", "bigwalk6", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk7", "bigwalk7", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk8", "bigwalk8", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("bigwalk9", "bigwalk9", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("bigwalk10", "bigwalk10", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk11", "bigwalk11", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("bigwalk12", "bigwalk12", 0, 0, 96, 92, 0x00FF00);

	op->AddPic("-bigwalk0", "-bigwalk0", 0, 0, 92, 96, 0x00FF00);
	op->AddPic("-bigwalk1", "-bigwalk1", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("-bigwalk2", "-bigwalk2", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("-bigwalk3", "-bigwalk3", 0, 0, 92, 92, 0x00FF00);
	op->AddPic("-bigwalk4", "-bigwalk4", 0, 0, 92, 88, 0x00FF00);
	op->AddPic("-bigwalk5", "-bigwalk5", 0, 0, 96, 84, 0x00FF00);
	op->AddPic("-bigwalk6", "-bigwalk6", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("-bigwalk7", "-bigwalk7", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("-bigwalk8", "-bigwalk8", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("-bigwalk9", "-bigwalk9", 0, 0, 96, 96, 0x00FF00);
	op->AddPic("-bigwalk10", "-bigwalk10", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("-bigwalk11", "-bigwalk11", 0, 0, 96, 92, 0x00FF00);
	op->AddPic("-bigwalk12", "-bigwalk12", 0, 0, 96, 92, 0x00FF00);


	m_Ani[0].AddFrame("bigwalk0", -2, -47, 4);
	m_Ani[0].AddFrame("bigwalk1", 0, -47, 4);
	m_Ani[0].AddFrame("bigwalk2", 0, -45, 4);
	m_Ani[0].AddFrame("bigwalk3", -2, -45, 4);
	m_Ani[0].AddFrame("bigwalk4", -2, -43, 4);
	m_Ani[0].AddFrame("bigwalk5", -4, -41, 4);
	m_Ani[0].AddFrame("bigwalk6", -4, -45, 4);
	m_Ani[0].AddFrame("bigwalk7", -4, -45, 4);
	m_Ani[0].AddFrame("bigwalk8", -4, -47, 4);
	m_Ani[0].AddFrame("bigwalk9", -4, -47, 4);
	m_Ani[0].AddFrame("bigwalk10", -4, -45, 4);
	m_Ani[0].AddFrame("bigwalk11", -4, -45, 4);
	m_Ani[0].AddFrame("bigwalk12", -4, -45, 4);

	m_Ani[1].AddFrame("-bigwalk0", 2, -47, 4);
	m_Ani[1].AddFrame("-bigwalk1", 0, -47, 4);
	m_Ani[1].AddFrame("-bigwalk2", 0, -45, 4);
	m_Ani[1].AddFrame("-bigwalk3", 2, -45, 4);
	m_Ani[1].AddFrame("-bigwalk4", 2, -43, 4);
	m_Ani[1].AddFrame("-bigwalk5", 4, -41, 4);
	m_Ani[1].AddFrame("-bigwalk6", 4, -45, 4);
	m_Ani[1].AddFrame("-bigwalk7", 4, -45, 4);
	m_Ani[1].AddFrame("-bigwalk8", 4, -47, 4);
	m_Ani[1].AddFrame("-bigwalk9", 4, -47, 4);
	m_Ani[1].AddFrame("-bigwalk10", 4, -45, 4);
	m_Ani[1].AddFrame("-bigwalk11", 4, -45, 4);
	m_Ani[1].AddFrame("-bigwalk12", 4, -45, 4);
}

void CKirby_bigwalk::Run()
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
	r->SetRect(0, -42, 100, 88);
	r->Update();

	int lastDir = sx->dir;

	if (gi->GetKeyDown(_GI_K_K))
	{
		sx->state = DIR_UP;
	}
	if (gi->GetKeyDown(_GI_K_S))
	{
		m_tag->SetNextAct("kirby_swallow");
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
		if (sx->face == RIGHT)
		{
			sx->curSpeed -= sx->a * CKJ::GetKJ()->GetDeltaTime() * sx->big;
			if (sx->curSpeed.x <= 0)
				sx->curSpeed.x = 0;
			sx->pos.x += sx->curSpeed.x;
		}
		else if (sx->face == LEFT)
		{
			sx->curSpeed += sx->a * CKJ::GetKJ()->GetDeltaTime() * sx->big;
			if (sx->curSpeed.x >= 0)
				sx->curSpeed.x = 0;
			sx->pos.x += sx->curSpeed.x;
		}
		if (sx->curSpeed.x == 0)
		{
			m_tag->SetNextAct("kirbybig_idle");
			m_Ani[m_curA].RePlay();
		}
	}
	if (lastDir - sx->dir > 1 || lastDir - sx->dir < -1)
	{
		m_tag->SetNextAct("kirbybig_flip");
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
		m_tag->SetNextAct("kirbybig_jumpup");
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
		m_tag->SetNextAct("kirbybig_down");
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

void CKirby_bigwalk::End()
{
}

void CKirby_bigwalk::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_bigwalk::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
