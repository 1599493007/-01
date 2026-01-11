#include "boss1_idle.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"
#include "HWManager.h"

CBoss1_idle::CBoss1_idle()
{
	m_Ani = 0;
	m_ALen = 0;
}

CBoss1_idle::~CBoss1_idle()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CBoss1_idle::Init()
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

	for (int i = 0; i < 3; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\idle\\idle_0%d.bmp", i);
		sprintf_s(str2, 128, "boss_idle%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("boss_idle0", "boss_idle0", 0, 0, 212, 296, 0x00FF00);
	op->AddPic("boss_idle1", "boss_idle1", 0, 0, 212, 316, 0x00FF00);
	op->AddPic("boss_idle2", "boss_idle2", 0, 0, 212, 324, 0x00FF00);

	m_Ani[0].AddFrame("boss_idle0", 1, -149, 4);
	m_Ani[0].AddFrame("boss_idle1", 1, -158, 80);
	m_Ani[0].AddFrame("boss_idle2", 1, -160, 4);

	op->AddBmp("pic\\enemy\\boss\\attack\\hand_03.bmp", "hand3");
	op->AddPic("hand3", "hand3", 0, 0, 168, 120, 0x00FF00);
	m_Ani[1].AddFrame("hand3", -2, -59, 4);

	CRect* dr = new CRect;
	ESX* esx = m_tag->GetSX();
	dr->SetRect(-550, -300, 1000, 880);
	dr->SetTag(&esx->pos.x, &esx->pos.y);
	dr->Update();
	m_Ani[0].AddDR(0, dr, 1);
	m_Ani[0].AddDR(1, dr, 1);
	m_Ani[0].AddDR(2, dr, 1);
}

void CBoss1_idle::Run()
{
	COutput* op = COutput::GetOP();
	ESX* esx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CBM* bm = CBM::GetBM();

	m_Ani[m_curA].SetPos(esx->pos.x, esx->pos.y);
	m_Ani[m_curA].Run();
	if (m_Ani[m_curA].GetState() == A_STOP)
	{
		m_Ani[m_curA].RePlay();
	}
	m_Ani[1].SetPos(esx->pos.x + 130, esx->pos.y + 140);
	m_Ani[1].Run();
	m_Ani[1].RePlay();
	r->SetTag(&esx->pos.x, &esx->pos.y);	
	r->SetRect(75, -300, 270, 880);
	r->Update();

	CHWManager* hbm = CHWManager::GetHWManager();
	if (hbm->isDetected(r))
	{
		esx->hp -= 1;
		SetNext("boss_damage");
		m_Ani[m_curA].RePlay();
	}

	if (esx->hp <= 0)
	{
		SetNext("boss_death");
		m_Ani[m_curA].RePlay();
	}

	FRAME* f = m_tag->GetFrame();
	if (f->dr)
	{
		f->dr->Update();
		CHero* hero = CHero::GetHero();
		CRect* hr = hero->GetRect();
		if (f->dr->isDetected(hr))
		{
			SetNext("boss_attack1");
			m_Ani[m_curA].RePlay();
		}
	}
}

void CBoss1_idle::End()
{
}

void CBoss1_idle::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CBoss1_idle::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
