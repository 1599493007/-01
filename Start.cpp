#include "Start.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "KJ.h"
#include "SaveManager.h"
#include "Hero.h"

void CS::Init()
{
	index = 365;
	COutput* op = COutput::GetOP();
	char str1[128];
	char str2[128];
	for (int i = 365; i < 501; ++i)
	{
		sprintf_s(str1, 128, "pic\\start\\开场动画%d.bmp", i);
		sprintf_s(str2, 128, "start%d", i);
		op->AddBmp(str1, str2);
	}
	for (int i = 365; i < 501; ++i)
	{
		sprintf_s(str1, 128, "start%d", i);
		op->AddPic(str1, str1, 0, 0, 1000, 800, 0x00FF00);
	}
}

void CS::Run()
{
	COutput* op = COutput::GetOP();
	CGameInput* gi = CGameInput::GetGI();

	char str1[128];

	sprintf_s(str1, 128, "start%d", index);
	op->DrawPic(str1, 500, 400);
	op->End();

	if (gi->GetKeyDown(_GI_K_RETURN))
	{
		CKJ* kj = CKJ::GetKJ();
		CSaveManager* saveMgr = CSaveManager::GetInstance();
		saveMgr->ClearSave();
		kj->SetNextScene("lobby");
	}

	if (gi->GetKeyDown(_GI_K_I))
	{
		CSaveManager* saveMgr = CSaveManager::GetInstance();
		std::string savedScene;
		Vector2 savedPos;

		if (saveMgr->LoadGame(savedScene, savedPos))
		{
			CKJ* kj = CKJ::GetKJ();
			kj->SetNextScene(savedScene.c_str());
		}
		else
		{
			CKJ* kj = CKJ::GetKJ();
			kj->SetNextScene("lobby");
		}
	}
	index += 1;
	if (index > 500)
		index = 365;
}

void CS::End()
{
}