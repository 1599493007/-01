#pragma once
#include "Weapon.h"

// 锁链武器类
class CChain : public CWeapon
{
public:
    void Init();     // 初始化锁链
    void Damage();   // 锁链命中或消失
};
