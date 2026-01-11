#pragma once
#include "Enemy.h"

// Enemy2类，继承自CEnemy（第二种敌人类型）
class CEnemy2 : public CEnemy
{
public:
    void Init();     // 初始化Enemy2
    void Damage();   // 处理伤害
};