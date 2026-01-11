#pragma once
#include "Scene.h"

class CLB : public CScene
{
	bool SWITCH;
public:
	void Init();
	void Run();
	void End();
	std::string GetSceneName() const override { return "lobby"; }
};