#include "kirby_damage.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "ItemManager.h"
#include "EnemyManager.h"

CKirby_damage::CKirby_damage()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_damage::~CKirby_damage()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CKirby_damage::Init()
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

	for (int i = 0; i < 9; ++i)
	{
		sprintf_s(str1, 128, "pic\\kirby\\kirby_damage\\damage_0%d.bmp", i);
		sprintf_s(str2, 128, "kirby_damage%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("kirby_damage0", "kirby_damage0", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("kirby_damage1", "kirby_damage1", 0, 0, 88, 68, 0x00FF00);
	op->AddPic("kirby_damage2", "kirby_damage2", 0, 0, 84, 72, 0x00FF00);
	op->AddPic("kirby_damage3", "kirby_damage3", 0, 0, 68, 80, 0x00FF00);
	op->AddPic("kirby_damage4", "kirby_damage4", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("kirby_damage5", "kirby_damage5", 0, 0, 88, 68, 0x00FF00);
	op->AddPic("kirby_damage6", "kirby_damage6", 0, 0, 88, 72, 0x00FF00);
	op->AddPic("kirby_damage7", "kirby_damage7", 0, 0, 76, 76, 0x00FF00);
	op->AddPic("kirby_damage8", "kirby_damage8", 0, 0, 76, 80, 0x00FF00);

	op->AddPic("-kirby_damage0", "-kirby_damage0", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("-kirby_damage1", "-kirby_damage1", 0, 0, 88, 68, 0x00FF00);
	op->AddPic("-kirby_damage2", "-kirby_damage2", 0, 0, 84, 72, 0x00FF00);
	op->AddPic("-kirby_damage3", "-kirby_damage3", 0, 0, 68, 80, 0x00FF00);
	op->AddPic("-kirby_damage4", "-kirby_damage4", 0, 0, 80, 72, 0x00FF00);
	op->AddPic("-kirby_damage5", "-kirby_damage5", 0, 0, 88, 68, 0x00FF00);
	op->AddPic("-kirby_damage6", "-kirby_damage6", 0, 0, 88, 72, 0x00FF00);
	op->AddPic("-kirby_damage7", "-kirby_damage7", 0, 0, 76, 76, 0x00FF00);
	op->AddPic("-kirby_damage8", "-kirby_damage8", 0, 0, 76, 80, 0x00FF00);

	m_Ani[0].AddFrame("kirby_damage0", -3, -43, 1);
	m_Ani[0].AddFrame("kirby_damage1", -3, -33, 1);
	m_Ani[0].AddFrame("kirby_damage2", -5, -35, 1);
	m_Ani[0].AddFrame("kirby_damage3", -5, -39, 1);
	m_Ani[0].AddFrame("kirby_damage4", -7, -35, 1);
	m_Ani[0].AddFrame("kirby_damage5", -3, -33, 1);
	m_Ani[0].AddFrame("kirby_damage6", -3, -35, 1);
	m_Ani[0].AddFrame("kirby_damage7", 3, -37, 1);
	m_Ani[0].AddFrame("kirby_damage8", 3, -39, 1);

	m_Ani[1].AddFrame("-kirby_damage0", 3, -43, 1);
	m_Ani[1].AddFrame("-kirby_damage1", 3, -33, 1);
	m_Ani[1].AddFrame("-kirby_damage2", 5, -35, 1);
	m_Ani[1].AddFrame("-kirby_damage3", 5, -39, 1);
	m_Ani[1].AddFrame("-kirby_damage4", 7, -35, 1);
	m_Ani[1].AddFrame("-kirby_damage5", 3, -33, 1);
	m_Ani[1].AddFrame("-kirby_damage6", 3, -35, 1);
	m_Ani[1].AddFrame("-kirby_damage7", -3, -37, 1);
	m_Ani[1].AddFrame("-kirby_damage8", -3, -39, 1);

}

void CKirby_damage::Run()
{
	COutput* op = COutput::GetOP();
	SX* sx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CBM* bm = CBM::GetBM();
	CHero* hero = CHero::GetHero();
	SX* hsx = hero->GetSX();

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
		if (sx->hp <= 0)
		{
			m_tag->SetNextAct("kirby_death");
		}
		else if (sx->hp > 0)
		{
			m_tag->SetNextAct("kirby_down");
		}
		m_Ani[m_curA].RePlay();
	}


	if (hsx->face == RIGHT)
		sx->pos.x -= sx->maxSpeed.x * 2;
	else
		sx->pos.x += sx->maxSpeed.x * 2;
	r->Update();
	if (bm->isCollision(r, sx->dir))
	{
		sx->curSpeed.x = 0;
		sx->dir = DIR_IDLE;
	}

	r->Update();
	if (bm->isCollision(r, DIR_DOWN))
	{
		sx->state = DIR_IDLE;
	}
}

void CKirby_damage::End()
{
}

void CKirby_damage::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CKirby_damage::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
