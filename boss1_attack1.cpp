#include "boss1_attack1.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"
#include "HWManager.h"
#include "EWManager.h"
#include "Stone.h"
#include <time.h>

CBoss1_attack1::CBoss1_attack1()
{
	m_Ani = 0;
	m_ALen = 0;
}

CBoss1_attack1::~CBoss1_attack1()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CBoss1_attack1::Init()
{
	srand(time(0));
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

	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\attack\\attack_0%d.bmp", i);
		sprintf_s(str2, 128, "boss_attack%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("boss_attack0", "boss_attack0", 0, 0, 208, 376, 0x00FF00);
	op->AddPic("boss_attack1", "boss_attack1", 0, 0, 212, 368, 0x00FF00);

	m_Ani[0].AddFrame("boss_attack0", 1, -188, 40);
	m_Ani[0].AddFrame("boss_attack1", -1, -184, 12);

	for (int i = 0; i < 4; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\attack\\hand_0%d.bmp", i);
		sprintf_s(str2, 128, "hand%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("hand0", "hand0", 0, 0, 168, 128, 0x00FF00);
	op->AddPic("hand1", "hand1", 0, 0, 164, 116, 0x00FF00);
	op->AddPic("hand2", "hand2", 0, 0, 168, 100, 0x00FF00);
	op->AddPic("hand3", "hand3", 0, 0, 168, 120, 0x00FF00);

	m_Ani[1].AddFrame("hand0", -2, -63, 40);
	m_Ani[1].AddFrame("hand1", 0, -97, 4);
	m_Ani[1].AddFrame("hand2", -2, -65, 4);
	m_Ani[1].AddFrame("hand3", -2, -59, 4);

	m_Ani[0].RePlay();
	m_Ani[1].RePlay();
}

void CBoss1_attack1::Run()
{
	COutput* op = COutput::GetOP();
	ESX* esx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CBM* bm = CBM::GetBM();
	CHero* hero = CHero::GetHero();
	SX* hsx = hero->GetSX();

	m_Ani[0].SetPos(esx->pos.x, esx->pos.y);
	m_Ani[0].Run();
	if (m_Ani[0].GetState() == A_STOP)
	{
		m_Ani[0].RePlay();
	}
	m_Ani[1].SetPos(esx->pos.x + 130, esx->pos.y + 140);
	m_Ani[1].Run();
	if (m_Ani[1].GetState() == A_STOP)
	{
		m_Ani[1].RePlay();
	}

	count += 1;
	if (m_Ani[1].GetCurFrameI() == 3 && count % 10 == 0)
	{
		count = 0;
		CEWManager* ebm = CEWManager::GetEWManager();
		CWeapon* stone = new CStone;
		BSX* ssx = stone->GetSX();
		ssx->pos.x = hsx->pos.x;
		ssx->pos.y = hsx->pos.y - 600;
		stone->Init();
		ebm->AddWeapon(stone);

		if (rand() % 100 < 70)
			m_tag->SetNextAct("boss_attack1");
		else
			m_tag->SetNextAct("boss_attack2");
		m_Ani[m_curA].RePlay();
	}

	CHWManager* hbm = CHWManager::GetHWManager();
	if (hbm->isDetected(r))
	{
		esx->hp -= 1;
		SetNext("boss_damage");
		m_Ani[m_curA].RePlay();
	}
}

void CBoss1_attack1::End()
{
}

void CBoss1_attack1::SetNext(const char* key)
{
	m_tag->SetNextAct(key);

}

FRAME* CBoss1_attack1::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
