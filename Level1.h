#pragma once
#include "Scene.h"

class CLV1 : public CScene  // 关卡1场景类，继承自场景基类
{
    bool SWITCH;  // 调试开关：是否显示碰撞框等调试信息

public:
    void Init();   // 初始化场景
    void Run();    // 运行场景逻辑
    void End();    // 结束场景，清理资源

    std::string GetSceneName() const override { return "level1"; }  // 返回场景名称
};