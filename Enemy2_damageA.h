#pragma once
#include "ActionEnemy.h"

class CAni;
class CEnemy2;

// Enemy2伤害A动作类（近距离接触伤害）
class CEnemy2_DamageA : public CAct
{
    CAni* m_Ani;  // 动画数组指针
    int m_ALen;   // 动画数组长度
    int m_curA;   // 当前动画索引

public:
    CEnemy2_DamageA();
    ~CEnemy2_DamageA();
    virtual void Init();
    virtual void Run();
    virtual void End();
    virtual void SetNext(const char* key);
    virtual FRAME* GetFrame();
};