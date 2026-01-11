#include "Boss1_attack2.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"
#include "HWManager.h"
#include "Enemy1.h"
#include "EnemyManager.h"

CBoss1_attack2::CBoss1_attack2()
{
	m_Ani = 0;
	m_ALen = 0;

}

CBoss1_attack2::~CBoss1_attack2()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}

}

void CBoss1_attack2::Init()
{
	count = 0;
	m_curA = 0;
	m_bHasEnemyInField = false;
	if (m_Ani)
		return;
	m_ALen = 2;
	m_Ani = new CAni[m_ALen];
	for (int i = 0; i < m_ALen; ++i)
		m_Ani[i].Init();
	COutput* op = COutput::GetOP();
	char str1[128];
	char str2[128];

	for (int i = 2; i < 5; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\boss\\attack\\attack_0%d.bmp", i);
		sprintf_s(str2, 128, "boss_attack%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("boss_attack2", "boss_attack2", 0, 0, 209, 370, 0x00FF00);
	op->AddPic("boss_attack3", "boss_attack3", 0, 0, 209, 370, 0x00FF00);
	op->AddPic("boss_attack4", "boss_attack4", 0, 0, 209, 370, 0x00FF00);

	m_Ani[0].AddFrame("boss_attack2", -1, -174, 4);
	m_Ani[0].AddFrame("boss_attack3", -2, -166, 4);
	m_Ani[0].AddFrame("boss_attack4", -1, -149, 24);

	op->AddBmp("pic\\enemy\\boss\\attack\\hand_03.bmp", "hand3");
	op->AddPic("hand3", "hand3", 0, 0, 168, 120, 0x00FF00);
	m_Ani[1].AddFrame("hand3", -2, -59, 8);
	m_Ani[1].RePlay();
}

void CBoss1_attack2::Run()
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
		m_Ani[1].RePlay();

	count += 1;

	CEM* em = CEM::GetEM();
	bool hasEnemy1 = false;

	for (int i = 0; i < em->GetSize(); ++i)
	{
		CEnemy* enemy = em->GetEnemy(i);
		CEnemy1* enemy1 = dynamic_cast<CEnemy1*>(enemy);
		if (enemy1 != nullptr)
		{
			hasEnemy1 = true;
			break;
		}
	}

	if (m_Ani[0].GetCurFrameI() == 2 && count % 20 == 0 && !hasEnemy1)
	{
		count = 0;
		CEnemy* e1 = new CEnemy1;
		ESX* e1sx = e1->GetSX();
		e1sx->pos.x = esx->pos.x;
		e1sx->pos.y = esx->pos.y;
		e1->Init();
		em->AddEnemy(e1);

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

void CBoss1_attack2::End()
{
}

void CBoss1_attack2::SetNext(const char* key)
{
	m_tag->SetNextAct(key);

}

FRAME* CBoss1_attack2::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
