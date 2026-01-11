#include "Stone_move.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"


CStone_move::CStone_move()
{
    m_Ani = 0;
    m_ALen = 0;

}

CStone_move::~CStone_move()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}

}

void CStone_move::Init()
{
	BSX* bsx = m_tag->GetSX();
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

	for (int i = 0; i < 8; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\weapon\\weapon_0%d.bmp", i);
		sprintf_s(str2, 128, "stone_weapon%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("stone_weapon0", "stone_weapon0", 0, 0, 84, 80, 0x00FF00);
	op->AddPic("stone_weapon1", "stone_weapon1", 0, 0, 76, 88, 0x00FF00);
	op->AddPic("stone_weapon2", "stone_weapon2", 0, 0, 80, 84, 0x00FF00);
	op->AddPic("stone_weapon3", "stone_weapon3", 0, 0, 88, 76, 0x00FF00);
	op->AddPic("stone_weapon4", "stone_weapon4", 0, 0, 84, 80, 0x00FF00);
	op->AddPic("stone_weapon5", "stone_weapon5", 0, 0, 76, 88, 0x00FF00);
	op->AddPic("stone_weapon6", "stone_weapon6", 0, 0, 80, 84, 0x00FF00);
	op->AddPic("stone_weapon7", "stone_weapon7", 0, 0, 88, 76, 0x00FF00);

	m_Ani[0].AddFrame("stone_weapon0", 4, -40, 4);
	m_Ani[0].AddFrame("stone_weapon1", 0, -44, 4);
	m_Ani[0].AddFrame("stone_weapon2", 0, -41, 4);
	m_Ani[0].AddFrame("stone_weapon3", -1, -37, 4);
	m_Ani[0].AddFrame("stone_weapon4", 0, -39, 4);
	m_Ani[0].AddFrame("stone_weapon5", 0, -43, 4);
	m_Ani[0].AddFrame("stone_weapon6", -2, -41, 4);
	m_Ani[0].AddFrame("stone_weapon7", 1, -37, 4);

}

void CStone_move::Run()
{
	CRect* r = m_tag->GetRect();
	BSX* bsx = m_tag->GetSX();

	CHero* hero = CHero::GetHero();
	SX* hsx = hero->GetSX();

	m_Ani[m_curA].SetPos(bsx->pos.x, bsx->pos.y);
	m_Ani[m_curA].Run();
	if (m_Ani[m_curA].GetState() == A_STOP)
	{
		m_Ani[m_curA].RePlay();
	}

	r->SetTag(&bsx->pos.x, &bsx->pos.y);	
	if (bsx->dir == RIGHT)
		r->SetRect(20, -40, 80, 80);
	else if (bsx->dir == LEFT)
		r->SetRect(-20, -40, 80, 80);
	r->Update();

	bsx->pos.y += bsx->speed;

	CBM* bm = CBM::GetBM();
	if (bm->isCollision(r, bsx->dir))
	{
		SetNext("stone_damage");
		m_Ani[m_curA].RePlay();
	}

	CRect* hr = hero->GetRect();
	if (r->isDetected(hr))
	{
		SetNext("stone_damage");
		m_Ani[m_curA].RePlay();
	}
}

void CStone_move::End()
{
}

void CStone_move::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CStone_move::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
