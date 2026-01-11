#include "boss1_death.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"
#include "HWManager.h"

CBoss1_death::CBoss1_death()
{
	m_Ani = 0;
	m_ALen = 0;

}

CBoss1_death::~CBoss1_death()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}

}

void CBoss1_death::Init()
{
	count = 0;
	m_curA = 0;
	if (m_Ani)
		return;
	m_ALen = 3;
	m_Ani = new CAni[m_ALen];
	for (int i = 0; i < m_ALen; ++i)
		m_Ani[i].Init();
	COutput* op = COutput::GetOP();
	char str1[128];
	char str2[128];

	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\death\\death_0%d.bmp", i);
		sprintf_s(str2, 128, "stone_death%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("stone_death0", "stone_death0", 0, 0, 212, 444, 0x00FF00);
	op->AddPic("stone_death1", "stone_death1", 0, 0, 208, 432, 0x00FF00);

	m_Ani[0].AddFrame("stone_death0", 1, -133, 12);
	m_Ani[0].AddFrame("stone_death1", -1, -135, 12);

	for (int i = 0; i < 6; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\death\\enemy_death0%d.bmp", i);
		sprintf_s(str2, 128, "boss_deathtx%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("boss_deathtx0", "boss_deathtx0", 0, 0, 192, 192, 0x00FF00);
	op->AddPic("boss_deathtx1", "boss_deathtx1", 0, 0, 232, 112, 0x00FF00);
	op->AddPic("boss_deathtx2", "boss_deathtx2", 0, 0, 344, 340, 0x00FF00);
	op->AddPic("boss_deathtx3", "boss_deathtx3", 0, 0, 268, 132, 0x00FF00);
	op->AddPic("boss_deathtx4", "boss_deathtx4", 0, 0, 128, 128, 0x00FF00);
	op->AddPic("boss_deathtx5", "boss_deathtx5", 0, 0, 228, 144, 0x00FF00);

	m_Ani[1].AddFrame("boss_deathtx0", 1, -133, 4);
	m_Ani[1].AddFrame("boss_deathtx1", -1, -135, 4);
	m_Ani[1].AddFrame("boss_deathtx2", 1, -133, 4);
	m_Ani[1].AddFrame("boss_deathtx3", -1, -135, 4);
	m_Ani[1].AddFrame("boss_deathtx4", 1, -133, 4);
	m_Ani[1].AddFrame("boss_deathtx5", -1, -135, 4);
	m_Ani[1].RePlay();

	op->AddBmp("pic\\enemy\\boss\\attack\\hand_03.bmp", "hand3");
	op->AddPic("hand3", "hand3", 0, 0, 168, 120, 0x00FF00);
	m_Ani[2].AddFrame("hand3", -2, -59, 8);
	m_Ani[2].RePlay();
}

void CBoss1_death::Run()
{
	COutput* op = COutput::GetOP();
	ESX* esx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CBM* bm = CBM::GetBM();

	m_Ani[0].SetPos(esx->pos.x, esx->pos.y);
	m_Ani[0].Run();
	if (m_Ani[0].GetState() == A_STOP)
	{
		m_Ani[0].RePlay();
	}
	m_Ani[1].SetPos(esx->pos.x, esx->pos.y);
	m_Ani[1].Run();
	if (m_Ani[1].GetState() == A_STOP)
	{
		count += 1;
		if (count > 1)
			m_Ani[1].Stop();
		else
			m_Ani[1].RePlay();
	}
	m_Ani[2].SetPos(esx->pos.x + 130, esx->pos.y + 140);
	m_Ani[2].Run();
	if (m_Ani[2].GetState() == A_STOP)
		m_Ani[2].RePlay();

	r->SetTag(&esx->pos.x, &esx->pos.y);
	r->SetRect(75, -300, 1, 1);
	r->Update();

	m_tag->isDead = true;
}

void CBoss1_death::End()
{
}

void CBoss1_death::SetNext(const char* key)
{
}

FRAME* CBoss1_death::GetFrame()
{
    return nullptr;
}
