#include "Stone_damage.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"

CStone_damage::CStone_damage()
{
    m_Ani = 0;
    m_ALen = 0;

}

CStone_damage::~CStone_damage()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}

}

void CStone_damage::Init()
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


	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\weapon\\stonedamage_0%d.bmp", i);
		sprintf_s(str2, 128, "stonedamage%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("stonedamage0", "stonedamage0", 0, 0, 80, 80, 0x00FF00);
	op->AddPic("stonedamage1", "stonedamage1", 0, 0, 80, 80, 0x00FF00);

	m_Ani[0].AddFrame("stonedamage0", 20, -40, 4);
	m_Ani[0].AddFrame("stonedamage1", 20, -40, 4);

	m_Ani[0].RePlay();
}

void CStone_damage::Run()
{
	COutput* op = COutput::GetOP();
	CRect* r = m_tag->GetRect();
	BSX* bsx = m_tag->GetSX();
	CBM* bm = CBM::GetBM();

	CHero* hero = CHero::GetHero();
	SX* hsx = hero->GetSX();

	m_Ani[m_curA].SetPos(bsx->pos.x, bsx->pos.y);
	m_Ani[m_curA].Run();
	if (m_Ani[m_curA].GetState() == A_STOP)
	{
		m_tag->Damage();
	}

}

void CStone_damage::End()
{
}

void CStone_damage::SetNext(const char* key)
{
	m_tag->SetNextAct(key);

}

FRAME* CStone_damage::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
