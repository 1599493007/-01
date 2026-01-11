#include "boss1_damage.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"
#include "HWManager.h"
#include <time.h> 


CBoss1_damage::CBoss1_damage()
{
	m_Ani = 0;
	m_ALen = 0;
}

CBoss1_damage::~CBoss1_damage()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CBoss1_damage::Init()
{
	srand(time(0));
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
		sprintf_s(str1, 128, "pic\\enemy\\boss\\damage\\damage_0%d.bmp", i);
		sprintf_s(str2, 128, "boss_damage%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("boss_damage0", "boss_damage0", 0, 0, 208, 388, 0x00FF00);
	op->AddPic("boss_damage1", "boss_damage1", 0, 0, 212, 376, 0x00FF00);

	m_Ani[0].AddFrame("boss_damage0", -1, -193, 4);
	m_Ani[0].AddFrame("boss_damage1", 1, -167, 4);

	m_Ani[0].RePlay();

	op->AddBmp("pic\\enemy\\boss\\attack\\hand_03.bmp", "hand3");
	op->AddPic("hand3", "hand3", 0, 0, 168, 120, 0x00FF00);
	m_Ani[1].AddFrame("hand3", -2, -59, 8);
	m_Ani[1].RePlay();
}

void CBoss1_damage::Run()
{
	COutput* op = COutput::GetOP();
	ESX* esx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CBM* bm = CBM::GetBM();
	CHero* hero = CHero::GetHero();
	SX* hsx = hero->GetSX();

	m_Ani[m_curA].SetPos(esx->pos.x, esx->pos.y);
	m_Ani[m_curA].Run();
	if (m_Ani[m_curA].GetState() == A_STOP)
	{
		if (esx->hp <= 0)
		{
			m_tag->SetNextAct("boss_death");
		}
		else if (esx->hp > 0)
		{
			if(rand() % 100 < 70)
				m_tag->SetNextAct("boss_attack1");
			else
				m_tag->SetNextAct("boss_attack2");
		}
		m_Ani[m_curA].RePlay();
	}

	m_Ani[1].SetPos(esx->pos.x + 130, esx->pos.y + 140);
	m_Ani[1].Run();
	if (m_Ani[1].GetState() == A_STOP)
		m_Ani[1].RePlay();
}

void CBoss1_damage::End()
{
}

void CBoss1_damage::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CBoss1_damage::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
