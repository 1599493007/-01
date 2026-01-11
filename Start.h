#pragma once
#include "Scene.h"
class CAni;
class CS : public CScene
{
	int index;
public:
	void Init();
	void Run();
	void End();
	std::string GetSceneName() const override { return "start"; }
};