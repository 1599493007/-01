#pragma once
#include "Weapon.h"

// 链节武器类（组成链条的单个链节）
class CChainLink : public CWeapon
{
public:
    void Init();     // 初始化链节
    void Damage();   // 链节被销毁
};