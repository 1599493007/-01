#pragma once
#include "Item.h"

class CMirror : public CItem
{
	const char* m_nextScene;
public:
	void Init();
	void Damage();
	void SetNextScene(const char* nextScene);
	const char* GetNextScene();
};