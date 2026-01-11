#include "kirby_death.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"


CKirby_death::CKirby_death()
{
    m_Ani = 0;
    m_ALen = 0;

}

CKirby_death::~CKirby_death()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}

}

void CKirby_death::Init()
{
	m_curA = 0;
	if (m_Ani)
		return;
	m_ALen = 1;
	m_Ani = new CAni[m_ALen];
	for (int i = 0; i < m_ALen; ++i)
		m_Ani[i].Init();
	COutput* op = COutput::GetOP();
	char str1[128];
	char str2[128];

	for (int i = 0; i < 1; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_damage\\damage_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_damage%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("kirby_damage0", "kirby_damage0", 0, 0, 88, 88, 0x00FF00);
	m_Ani[0].AddFrame("kirby_damage0", -3, -43, 1);
}

void CKirby_death::Run()
{
	COutput* op = COutput::GetOP();
	SX* sx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CHero* hero = CHero::GetHero();
	SX* hsx = hero->GetSX();

	m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y);
	m_Ani[m_curA].Run();
	if (m_Ani[m_curA].GetState() == A_STOP)
	{
		m_Ani[m_curA].RePlay();
	}

	sx->curSpeed.y -= 50 * CKJ::GetKJ()->GetDeltaTime();
	if (sx->curSpeed.y <= -sx->maxSpeed.y)
	{
		sx->curSpeed.y = -sx->maxSpeed.y;
	}
	sx->pos.y -= sx->curSpeed.y;

	CGameInput* gi = CGameInput::GetGI();
	if (gi->GetKeyDown(_GI_K_R))
	{
		m_tag->SetNextAct("kirby_idle");
		m_Ani[m_curA].RePlay();
	}
}

void CKirby_death::End()
{
}

void CKirby_death::SetNext(const char* key)
{
}

FRAME* CKirby_death::GetFrame()
{
    return nullptr;
}
