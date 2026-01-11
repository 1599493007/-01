#pragma once
#include "Weapon.h"

class CStar : public CWeapon  // 星星武器类，继承自武器基类
{
public:
    void Init();     // 初始化武器
    void Damage();   // 伤害处理（击中目标后）
};