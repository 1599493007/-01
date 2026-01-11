#include "kirby_big_downend.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "HWManager.h"
#include "Star.h"

CKirby_bigdownend::CKirby_bigdownend()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_bigdownend::~CKirby_bigdownend()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_bigdownend::Init()
{
	count = 0;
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

	op->AddBmpAndMirror("pic\\kirby_big\\kirby_bigjump\\bigjump_06.bmp", "bigjump6");

	op->AddPic("bigjump6", "bigjump6", 0, 0, 116, 72, 0x00FF00);
	op->AddPic("-bigjump6", "-bigjump6", 0, 0, 116, 72, 0x00FF00);

	m_Ani[0].AddFrame("bigjump6", 2, -36, 10);
	m_Ani[1].AddFrame("-bigjump6", -2, -36, 10);
}

void CKirby_bigdownend::Run()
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
	count += 1;
	if (count > 2)
	{
		count = 0;
		m_tag->SetNextAct("kirbybig_idle");
		m_Ani[m_curA].RePlay();
	}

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
		m_Ani[m_curA].RePlay();
	}
}

void CKirby_bigdownend::End()
{
}

void CKirby_bigdownend::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_bigdownend::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
