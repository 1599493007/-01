#pragma once
#include "Scene.h"
#include "Vector2.h"

class CLV2 : public CScene
{
	bool once;
	bool SWITCH;
	bool cameraMove;
	bool cameraMoveback;
	int stay;
	Vector2 cameraPos;
public:
	void Init();
	void Run();
	void End();
	std::string GetSceneName() const override { return "level2"; }
};