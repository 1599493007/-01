#pragma once
#include "Enemy.h"

// Enemy3类，继承自CEnemy（第三种敌人类型）
class CEnemy3 : public CEnemy
{
public:
    void Init();     // 初始化Enemy3
    void Damage();   // 处理伤害
};