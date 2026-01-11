#include "Lobby.h"
#include "GameOutPut.h"
#include "BarrierManager.h"
#include "Barrier.h"
#include "GameInput.h"
#include "Rect.h"
#include "Animation.h"
#include "Hero.h"
#include "Enemy.h"
#include "EnemyManager.h"
#include "Enemy1.h"
#include "Weapon.h"
#include "HWManager.h"
#include "KJ.h"
#include "Item.h"
#include "ItemManager.h"
#include "Mirror.h"
#include "SaveManager.h"

void CLB::Init()
{
	SWITCH = false;

	COutput* op = COutput::GetOP();

	op->AddBmp("pic\\bg\\lobby\\ground.bmp", "lobby_ground");
	op->AddBmp("pic\\bg\\lobby\\yj.bmp", "lobby_yj");

	op->AddPic("lobby_ground", "lobby_ground", 0, 0, 1984, 1204, 0xFFFFFF);
	op->AddPic("lobby_yj", "lobby_yj", 0, 0, 2000, 1200, 0xFFFFFF);

	char str1[128];
	char str2[128];
	for (int i = 0; i < 2; ++i)
	{
		sprintf_s(str1, 128, "pic\\UI\\kirby\\kirbyblood_0%d.bmp", i);
		sprintf_s(str2, 128, "kirbyblood%d", i);
		op->AddBmp(str1, str2);
	}
	op->AddPic("kirbyblood0", "kirbyblood0", 0, 0, 100, 56, 0x00FF00);
	op->AddPic("kirbyblood1", "kirbyblood1", 0, 0, 12, 48, 0x00FF00);

	CBM* bm = CBM::GetBM();
	CB* bar = new CB;
	bar->SetRect(0, 1060, 170, 100);
	bar->GetRect()->SetLeft(0);
	bar->GetRect()->SetTop(1060);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(165, 1000, 370, 150);
	bar->GetRect()->SetLeft(165);
	bar->GetRect()->SetTop(1000);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(500, 1060, 900, 100);
	bar->GetRect()->SetLeft(500);
	bar->GetRect()->SetTop(1060);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(1385, 1000, 370, 150);
	bar->GetRect()->SetLeft(1385);
	bar->GetRect()->SetTop(1000);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(1738, 1050, 240, 120);
	bar->GetRect()->SetLeft(1738);
	bar->GetRect()->SetTop(1050);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(33, 610, 189, 28);
	bar->GetRect()->SetLeft(33);
	bar->GetRect()->SetTop(610);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(290, 673, 187, 30);
	bar->GetRect()->SetLeft(290);
	bar->GetRect()->SetTop(673);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(610, 804, 700, 60);
	bar->GetRect()->SetLeft(610);
	bar->GetRect()->SetTop(800);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(1440, 674, 189, 28);
	bar->GetRect()->SetLeft(1440);
	bar->GetRect()->SetTop(674);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(1696, 610, 189, 28);
	bar->GetRect()->SetLeft(1696);
	bar->GetRect()->SetTop(610);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(52, 162, 282, 70);
	bar->GetRect()->SetLeft(52);
	bar->GetRect()->SetTop(162);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(847, 167, 222, 63);
	bar->GetRect()->SetLeft(847);
	bar->GetRect()->SetTop(167);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(1573, 167, 303, 67);
	bar->GetRect()->SetLeft(1573);
	bar->GetRect()->SetTop(167);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	CIM* im = CIM::GetIM();
	CItem* mirror = new CMirror;
	ISX* isx = mirror->GetSX();
	mirror->Init();
	isx->pos = Vector2(1213, 800);
	mirror->SetNextScene("level1");
	im->AddItem(mirror);

	CHero* hero = CHero::GetHero();
	SX* sx = hero->GetSX();
	hero->Init();
	if (sx->pos.x == 0 && sx->pos.y == 0)
	{
		sx->pos.x = 100;
		sx->pos.y = 608;
		sx->hp = 6;
	}
}

void CLB::Run()
{
	static bool firstRun = true;

	if (firstRun)
	{
		CSaveManager* saveMgr = CSaveManager::GetInstance();
		std::string savedScene;
		Vector2 savedPos;

		if (saveMgr->LoadGame(savedScene, savedPos))
		{
			if (savedScene == "lobby")
			{
				CHero* hero = CHero::GetHero();
				SX* sx = hero->GetSX();
				sx->pos = savedPos;
				sx->hp = 6;

				char debugMsg[256];
				sprintf_s(debugMsg, 256, "Lobby场景应用存档位置：(%.1f,%.1f)\n",
					savedPos.x, savedPos.y);
				OutputDebugStringA(debugMsg);
			}
		}

		firstRun = false;
	}
	COutput* op = COutput::GetOP();
	CGameInput* gi = CGameInput::GetGI();
	CKJ* kj = CKJ::GetKJ();

	CHero* hero = CHero::GetHero();
	SX* sx = hero->GetSX();
	CRect* hr = hero->GetRect();

	int offsetX = sx->pos.x - 1000 / 2;
	int offsetY = sx->pos.y - 800 / 2;
	if (offsetX < 0)
		offsetX = 0;
	else if (offsetX + 1000 - 1 >= 1984)
		offsetX = 1984 - 1000;
	if (offsetY < 0)
		offsetY = 0;
	else if (offsetY + 800 - 1 >= 1204)
		offsetY = 1204 - 800;

	op->SetPos(offsetX, offsetY);
	op->DrawYJ("lobby_yj", 0, 0, LEVEL_YJ1, 0.8);
	op->DrawPic("lobby_ground", 1984 / 2, 1204 / 2);

	op->DrawUI("kirbyblood0", 80, 750);
	for (int i = 0; i < sx->hp * 16;)
	{
		op->DrawUI("kirbyblood1", 40 + i, 750);
		i += 16;
	}

	CIM* im = CIM::GetIM();
	im->Run();
	CEM* em = CEM::GetEM();
	em->Run();
	hero->Run();
	if (sx->pos.x < 40)
		sx->pos.x = 40;
	else if (sx->pos.x > 1944)
		sx->pos.x = 1944;
	if (sx->pos.y < 90)
		sx->pos.y = 90;
	CHWManager* hbm = CHWManager::GetHWManager();
	hbm->Run();

	if (gi->GetKeyState(_GI_K_U) == _KS_DC)
	{
		CSaveManager* saveMgr = CSaveManager::GetInstance();
		saveMgr->SaveGame("lobby", sx->pos);
	}

	if (SWITCH)
	{
		CBM* bm = CBM::GetBM();
		int size = bm->GetSize();
		bm->ReIndex();
		for (int i = 0; i < size; ++i)
		{
			CB* bar = bm->GetCurBar();
			CRect* br = bar->GetRect();
			br->Update();
			op->DrawRect(br->left, br->right,
				br->top, br->bottom, RGB(0, 0, 0));
		}
		size = em->GetSize();
		em->ReIndex();
		for (int i = 0; i < size; ++i)
		{
			CEnemy* enemy = em->GetCurEnemy();
			CRect* er = enemy->GetRect();
			er->Update();
			op->DrawRect(er->left, er->right, er->top, er->bottom, RGB(0, 255, 0));

			FRAME* f = enemy->GetFrame();
			if (f)
			{
				for (int i = 0; i < f->drLen; ++i)
					op->DrawRect(f->dr[i].GetX() - f->dr[i].rw / 2, f->dr[i].GetX() + f->dr[i].rw / 2,
						f->dr[i].GetY() - f->dr[i].rh / 2, f->dr[i].GetY() + f->dr[i].rh / 2, RGB(0, 0, 255));
			}
		}
		FRAME* f = hero->GetFrame();
		if (f)
		{
			for (int i = 0; i < f->arLen; ++i)
				op->DrawRect(f->ar[i].GetX() - f->ar[i].rw / 2, f->ar[i].GetX() + f->ar[i].rw / 2,
					f->ar[i].GetY() - f->ar[i].rh / 2, f->ar[i].GetY() + f->ar[i].rh / 2, RGB(255, 0, 0));
		}
		op->DrawRect(hr->left, hr->right, hr->top, hr->bottom, RGB(0, 255, 0));
		size = hbm->GetSize();
		hbm->ReIndex();
		for (int i = 0; i < size; ++i)
		{
			CWeapon* bullet = hbm->GetCurWeapon();
			CRect* br = bullet->GetRect();
			br->Update();
			op->DrawRect(br->left, br->right, br->top, br->bottom, RGB(255, 0, 0));
		}
		if (gi->GetKeyDown(_GI_K_R))
		{
			sx->pos.x = 100;
			sx->pos.y = 1000;
		}
		size = im->GetSize();
		im->ReIndex();
		for (int i = 0; i < size; ++i)
		{
			CItem* item = im->GetCurItem();
			CRect* ir = item->GetRect();
			ir->Update();
			op->DrawRect(ir->left, ir->right, ir->top, ir->bottom, RGB(0, 0, 255));
		}

	}

	if (gi->GetKeyDown(_GI_K_R))
	{
		sx->pos.x = 1200;
		sx->pos.y = 700;
	}

	char str[128];
	sprintf_s(str, 128, "X = %.1f, Y = %.1f, curXSpeed = %.1f, curYSpeed = %.1f, dir = %d, state = %d, HP = %d",
		sx->pos.x, sx->pos.y,
		sx->curSpeed.x, sx->curSpeed.y,
		sx->dir, sx->state, sx->hp);
	op->DrawWenZi(str, 10, 20);

	if (gi->GetKeyState(_GI_K_P) == _KS_DC)
	{
		if (SWITCH)
			SWITCH = false;
		else
			SWITCH = true;
	}
}

void CLB::End()
{
	CBM* bm = CBM::GetBM();
	bm->ClearBars();

	CIM* im = CIM::GetIM();
	im->ClearItems();

	CEM* em = CEM::GetEM();
	em->ClearEnemies();

	CHero* hero = CHero::GetHero();
	hero->Init();
}