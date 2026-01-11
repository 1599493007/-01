#include "Level2.h"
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
#include "boss1.h"
#include "Weapon.h"
#include "HWManager.h"
#include "KJ.h"
#include "Item.h"
#include "ItemManager.h"
#include "EWManager.h"
#include "Mirror.h"
#include "SaveManager.h"

void CLV2::Init()
{
	once = true;
	stay = 0;
	cameraMoveback = false;
	cameraPos = Vector2(0, 40);
	cameraMove = true;
	SWITCH = false;

	COutput* op = COutput::GetOP();
	op->AddBmp("pic\\bg\\level2\\bg.bmp", "level2_bg");
	op->AddPic("level2_bg", "level2_bg", 0, 0, 1240, 1680, 0xFFFFFF);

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
	bar->SetRect(0, 1485, 1240, 200);
	bar->GetRect()->SetLeft(0);
	bar->GetRect()->SetTop(1485);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(0, 438, 200, 240);
	bar->GetRect()->SetLeft(0);
	bar->GetRect()->SetTop(438);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	bar = new CB;
	bar->SetRect(438, 0, 804, 195);
	bar->GetRect()->SetLeft(438);
	bar->GetRect()->SetTop(0);
	bar->GetRect()->Update();
	bm->AddBar(bar);

	CEM* em = CEM::GetEM();
	CEnemy* enemy = new CBoss1;
	ESX* e1sx = enemy->GetSX();
	enemy->Init();
	e1sx->pos = Vector2(1030, 1349);
	em->AddEnemy(enemy);

	CHero* hero = CHero::GetHero();
	SX* sx = hero->GetSX();
	hero->Init();
	if (sx->pos.x == 0 && sx->pos.y == 0)
	{
		sx->pos.x = 100;
		sx->pos.y = 200;
		sx->hp = 6;
	}
}

void CLV2::Run()
{
	static bool firstRun = true;

	if (firstRun)
	{
		CSaveManager* saveMgr = CSaveManager::GetInstance();
		std::string savedScene;
		Vector2 savedPos;

		if (saveMgr->LoadGame(savedScene, savedPos))
		{
			if (savedScene == "level2")
			{
				CHero* hero = CHero::GetHero();
				SX* sx = hero->GetSX();
				sx->pos = savedPos;
				sx->hp = 6;

				char debugMsg[256];
				sprintf_s(debugMsg, 256, "Level2场景应用存档位置：(%.1f,%.1f)\n",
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
	else if (offsetX + 1000 - 1 >= 1240)
		offsetX = 1240 - 1000;
	if (offsetY < 0)
		offsetY = 0;
	else if (offsetY + 800 - 1 >= 1680)
		offsetY = 1680 - 800;

	CEM* em = CEM::GetEM();

	if (cameraMove)
	{
		op->SetPos(cameraPos.x, cameraPos.y);
		stay += 1;
		if (stay > 15)
		{
			if (cameraPos.x < 240)
				cameraPos.x += 2;
			if (cameraPos.y < 880)
				cameraPos.y += 8;
			else
			{
				cameraMove = false;
				cameraMoveback = true;
			}
			em->Run();
		}
	}
	else if (cameraMoveback)
	{
		op->SetPos(cameraPos.x, cameraPos.y);
		stay += 1;
		if (stay > 140)
		{
			if (cameraPos.x > 0)
				cameraPos.x -= 2;
			if (cameraPos.y > 40)
				cameraPos.y -= 8;
			else
				cameraMoveback = false;
		}
	}
	else
		op->SetPos(offsetX, offsetY);

	op->DrawPic("level2_bg", 1240 / 2, 1680 / 2);
	op->DrawUI("kirbyblood0", 80, 750);
	for (int i = 0; i < sx->hp * 16;)
	{
		op->DrawUI("kirbyblood1", 40 + i, 750);
		i += 16;
	}

	if (gi->GetKeyState(_GI_K_U) == _KS_DC)
	{
		CSaveManager* saveMgr = CSaveManager::GetInstance();
		saveMgr->SaveGame("level2", sx->pos);
	}

	CIM* im = CIM::GetIM();
	im->Run();
	em->Run();
	hero->Run();
	if (sx->pos.x < 40)
		sx->pos.x = 40;
	else if (sx->pos.x > 960)
		sx->pos.x = 960;
	if (sx->pos.y < 90)
		sx->pos.y = 90;
	CEWManager* ebm = CEWManager::GetEWManager();
	ebm->Run();
	CHWManager* hbm = CHWManager::GetHWManager();
	hbm->Run();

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
		size = ebm->GetSize();
		ebm->ReIndex();
		for (int i = 0; i < size; ++i)
		{
			CWeapon* ebullet = ebm->GetCurWeapon();
			CRect* ebr = ebullet->GetRect();
			ebr->Update();
			op->DrawRect(ebr->left, ebr->right, ebr->top, ebr->bottom, RGB(255, 0, 0));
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
		sx->pos.x = 100;
		sx->pos.y = 200;
		sx->hp = 6;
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
	em->ReIndex();
	CEnemy* boss = em->GetCurEnemy();
	if (boss->isDead && once)
	{
		CItem* mirror = new CMirror;
		ISX* isx = mirror->GetSX();
		mirror->Init();
		isx->pos = Vector2(96, 1477);
		mirror->SetNextScene("lobby");
		im->AddItem(mirror);
		once = false;
	}
}

void CLV2::End()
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