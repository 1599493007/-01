#pragma once
#include <string>

class CScene  // 场景基类（抽象类）
{
public:
    virtual void Init() = 0;  // 纯虚函数：初始化场景
    virtual void Run() = 0;   // 纯虚函数：运行场景逻辑
    virtual void End() = 0;   // 纯虚函数：结束场景

    virtual std::string GetSceneName() const = 0;  // 纯虚函数：获取场景名称
};