#pragma once
#include "Weapon.h"

class CAir : public CWeapon  // 空气武器类，继承自CWeapon
{
public:
    void Init();     // 初始化武器
    void Damage();   // 处理伤害逻辑
};