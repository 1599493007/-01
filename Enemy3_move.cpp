#include "Enemy3_move.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy3.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Barrier.h"
#include "Hero.h"
#include "Weapon.h"
#include "HWManager.h"

CEnemy3_Move::CEnemy3_Move()
{
	m_Ani = 0;
	m_ALen = 0;
	attackCooldown = 0;
}

CEnemy3_Move::~CEnemy3_Move()
{
	if (m_Ani)
	{
		if (m_ALen == 1)
			delete m_Ani;
		else
			delete[] m_Ani;
	}
}

void CEnemy3_Move::Init()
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

	for (int i = 0; i < 8; ++i)
	{
		sprintf_s(str1, 128, "pic\\enemy\\waddle doo\\move_0%d.bmp", i);
		sprintf_s(str2, 128, "enemy3_move%d", i);
		op->AddBmpAndMirror(str1, str2);
	}
	op->AddPic("enemy3_move0", "enemy3_move0", 0, 0, 76, 88, 0x00FF00);
	op->AddPic("enemy3_move1", "enemy3_move1", 0, 0, 80, 88, 0x00FF00);
	op->AddPic("enemy3_move2", "enemy3_move2", 0, 0, 92, 68, 0x00FF00);
	op->AddPic("enemy3_move3", "enemy3_move3", 0, 0, 80, 84, 0x00FF00);
	op->AddPic("enemy3_move4", "enemy3_move4", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("enemy3_move5", "enemy3_move5", 0, 0, 80, 84, 0x00FF00);
	op->AddPic("enemy3_move6", "enemy3_move6", 0, 0, 92, 68, 0x00FF00);
	op->AddPic("enemy3_move7", "enemy3_move7", 0, 0, 80, 88, 0x00FF00);


	op->AddPic("-enemy3_move0", "-enemy3_move0", 0, 0, 76, 88, 0x00FF00);
	op->AddPic("-enemy3_move1", "-enemy3_move1", 0, 0, 80, 88, 0x00FF00);
	op->AddPic("-enemy3_move2", "-enemy3_move2", 0, 0, 92, 68, 0x00FF00);
	op->AddPic("-enemy3_move3", "-enemy3_move3", 0, 0, 80, 84, 0x00FF00);
	op->AddPic("-enemy3_move4", "-enemy3_move4", 0, 0, 88, 88, 0x00FF00);
	op->AddPic("-enemy3_move5", "-enemy3_move5", 0, 0, 80, 84, 0x00FF00);
	op->AddPic("-enemy3_move6", "-enemy3_move6", 0, 0, 92, 68, 0x00FF00);
	op->AddPic("-enemy3_move7", "-enemy3_move7", 0, 0, 80, 88, 0x00FF00);

	m_Ani[0].AddFrame("enemy3_move0", -5, -37, 4);
	m_Ani[0].AddFrame("enemy3_move1", -6, -37, 4);
	m_Ani[0].AddFrame("enemy3_move2", -6, -35, 4);
	m_Ani[0].AddFrame("enemy3_move3", -6, -35, 4);
	m_Ani[0].AddFrame("enemy3_move4", -9, -37, 4);
	m_Ani[0].AddFrame("enemy3_move5", -7, -35, 4);
	m_Ani[0].AddFrame("enemy3_move6", -7, -37, 4);
	m_Ani[0].AddFrame("enemy3_move7", -7, -37, 4);

	m_Ani[1].AddFrame("-enemy3_move0", -5, -37, 4);
	m_Ani[1].AddFrame("-enemy3_move1", -6, -37, 4);
	m_Ani[1].AddFrame("-enemy3_move2", -6, -35, 4);
	m_Ani[1].AddFrame("-enemy3_move3", -6, -35, 4);
	m_Ani[1].AddFrame("-enemy3_move4", -9, -37, 4);
	m_Ani[1].AddFrame("-enemy3_move5", -7, -35, 4);
	m_Ani[1].AddFrame("-enemy3_move6", -7, -37, 4);
	m_Ani[1].AddFrame("-enemy3_move7", -7, -37, 4);

	ESX* esx = m_tag->GetSX();
	CRect* dr = new CRect;
	dr->SetRect(-40, 100, 10, 200);
	dr->SetTag(&esx->pos.x, &esx->pos.y);
	dr->Update();
	m_Ani[0].AddDR(0, dr, 1);
	m_Ani[0].AddDR(1, dr, 1);
	m_Ani[0].AddDR(2, dr, 1);
	m_Ani[0].AddDR(3, dr, 1);
	m_Ani[0].AddDR(4, dr, 1);
	m_Ani[0].AddDR(5, dr, 1);
	m_Ani[0].AddDR(6, dr, 1);
	m_Ani[0].AddDR(7, dr, 1);

	dr = new CRect;
	dr->SetRect(40, 100, 10, 200);
	dr->SetTag(&esx->pos.x, &esx->pos.y);
	dr->Update();
	m_Ani[1].AddDR(0, dr, 1);
	m_Ani[1].AddDR(1, dr, 1);
	m_Ani[1].AddDR(2, dr, 1);
	m_Ani[1].AddDR(3, dr, 1);
	m_Ani[1].AddDR(4, dr, 1);
	m_Ani[1].AddDR(5, dr, 1);
	m_Ani[1].AddDR(6, dr, 1);
	m_Ani[1].AddDR(7, dr, 1);
}

void CEnemy3_Move::Run()
{
	COutput* op = COutput::GetOP();
	ESX* esx = m_tag->GetSX();
	CRect* r = m_tag->GetRect();
	CBM* bm = CBM::GetBM();

	if (esx->dir == DIR_RIGHT)
		m_curA = 1;
	else if (esx->dir == DIR_LEFT)
		m_curA = 0;

	m_Ani[m_curA].SetPos(esx->pos.x, esx->pos.y);
	m_Ani[m_curA].Run();
	if (m_Ani[m_curA].GetState() == A_STOP)
	{
		m_Ani[m_curA].RePlay();
	}

	r->SetTag(&esx->pos.x, &esx->pos.y);
	r->SetRect(0, -36, 80, 75);
	r->Update();

	// 攻击冷却管理
	if (attackCooldown > 0)
		attackCooldown--;

	// 获取玩家位置
	CHero* hero = CHero::GetHero();
	SX* heroSx = hero->GetSX();

	// 计算与玩家的距离
	float dx = heroSx->pos.x - esx->pos.x;
	float dy = heroSx->pos.y - esx->pos.y;
	float distanceX = (dx > 0) ? dx : -dx;
	float distanceY = (dy > 0) ? dy : -dy;

	// 如果玩家在范围内且冷却结束，触发攻击
	if (distanceX < 350 && distanceY < 100 && attackCooldown <= 0)
	{
		m_tag->SetNextAct("enemy3_attack");
		m_Ani[m_curA].RePlay();
		attackCooldown = 200;  // 设置冷却时间为200帧（约3.3秒）
		return;
	}

	if (esx->dir == DIR_LEFT)
		esx->pos.x -= esx->maxSpeed.x;
	else
		esx->pos.x += esx->maxSpeed.x;

	r->Update();
	if (bm->isCollision(r, esx->dir))
	{
		esx->curSpeed.x = 0;
		if (esx->dir == DIR_LEFT)
			esx->dir = DIR_RIGHT;
		else
			esx->dir = DIR_LEFT;
	}

	if (esx->dir == DIR_RIGHT)
		m_curA = 1;
	else if (esx->dir == DIR_LEFT)
		m_curA = 0;

	FRAME* f = hero->GetFrame();
	if (f)
	{
		if (r->isDetected(f->ar))
		{
			op->DrawRect(r->left, r->right, r->top, r->bottom, RGB(255, 0, 0));
			m_tag->SetNextAct("enemy3_damageA");
			m_Ani[m_curA].RePlay();
		}
	}

	CHWManager* bulletm = CHWManager::GetHWManager();
	int size = bulletm->GetSize();
	bulletm->ReIndex();
	for (int i = 0; i < size; ++i)
	{
		CWeapon* bullet = bulletm->GetCurWeapon();
		if (r->isDetected(bullet->GetRect()))
		{
			esx->hp -= 1;
			esx->curSpeed.y = 0;
			SetNext("enemy3_damageB");
			m_Ani[m_curA].RePlay();
		}
	}


	esx->curSpeed.y += esx->g * CKJ::GetKJ()->GetDeltaTime();
	if (esx->curSpeed.y >= esx->maxSpeed.y)
		esx->curSpeed.y = esx->maxSpeed.y;
	esx->pos.y += esx->curSpeed.y;
	r->Update();
	if (bm->isCollision(r, DIR_DOWN))
	{
		esx->state = DIR_IDLE;
	}

	f = m_tag->GetFrame();
	if (f->dr)
	{
		f->dr->Update();
		int size = bm->GetSize();
		bm->ReIndex();
		for (int i = 0; i < size; ++i)
		{
			CB* bar = bm->GetCurBar();
			CRect* br = bar->GetRect();
			if (!f->dr->isDetected(br))
			{
				if (esx->dir == DIR_LEFT)
					esx->dir = DIR_RIGHT;
				else
					esx->dir = DIR_LEFT;
			}
		}

	}
}

void CEnemy3_Move::End()
{
}

void CEnemy3_Move::SetNext(const char* key)
{
	m_tag->SetNextAct(key);
}

FRAME* CEnemy3_Move::GetFrame()
{
	return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}







