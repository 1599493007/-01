#pragma once
#include "Enemy.h"

// Enemy1类，继承自CEnemy
class CEnemy1 : public CEnemy
{
public:
    void Init();     // 初始化Enemy1
    void Damage();   // 处理伤害
};