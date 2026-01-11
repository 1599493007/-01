#pragma once
#include "Weapon.h"

// 飞镖武器类，继承自武器基类
class CDart : public CWeapon
{
public:
    void Init();     // 初始化飞镖武器
    void Damage();   // 伤害处理（击中目标后）
};
