#include "kirby_jump_down.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "EnemyManager.h"
#include "EWManager.h"

CKirby_down::CKirby_down()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_down::~CKirby_down()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_down::Init()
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

	for (int i = 7; i < 9; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_jump\\jump_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_jump%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_jump7", "kirby_jump7", 0, 0, 88, 80, 0x00FF00);
	op->AddPic("kirby_jump8", "kirby_jump8", 0, 0, 80, 76, 0x00FF00);

	op->AddPic("-kirby_jump7", "-kirby_jump7", 0, 0, 88, 80, 0x00FF00);
	op->AddPic("-kirby_jump8", "-kirby_jump8", 0, 0, 80, 76, 0x00FF00);

	m_Ani[0].AddFrame("kirby_jump7", -2, -40, 3);
	m_Ani[0].AddFrame("kirby_jump8", 0, -40, 3);

	m_Ani[1].AddFrame("-kirby_jump7", -2, -40, 3);
	m_Ani[1].AddFrame("-kirby_jump8", -4, -40, 3);
}

void CKirby_down::Run()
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
	if (gi->GetKeyState(_GI_K_K) == _KS_DC || gi->GetKeyState(_GI_K_W) == _KS_DC)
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
		sx->curSpeed -= sx->a * CKJ::GetKJ()->GetDeltaTime();
		if (sx->curSpeed.x <= 0)
			sx->curSpeed.x = 0;

		if(sx->face == RIGHT)
			sx->pos.x += sx->curSpeed.x;
		else if(sx->face == LEFT)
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
		m_tag->SetNextAct("kirby_idle");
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

void CKirby_down::End()
{
}

void CKirby_down::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_down::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
