#pragma once
#include "Item.h"

// 飞镖能力道具类（Cutter Ability Item）
// Enemy2被击败后掉落，卡比吃掉后获得飞镖能力
class CCutterItem : public CItem
{
public:
    void Init();     // 初始化道具
    void Damage();   // 被拾取（实际上是被销毁）
    const char* GetNextScene();  // 获取下一个场景（道具不切换场景）
    void SetNextScene(const char* nextScene);  // 设置下一个场景
};
