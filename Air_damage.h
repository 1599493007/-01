#pragma once
#include "ActionWeapon.h"

class CAni;
class CEnemy1;

// 空气武器受伤害动作类
class CAir_damage : public CAct
{
    CAni* m_Ani;    // 动画数组指针
    int m_ALen;     // 动画数组长度
    int m_curA;     // 当前动画索引

public:
    CAir_damage();
    ~CAir_damage();
    virtual void Init();
    virtual void Run();
    virtual void End();
    virtual void SetNext(const char* key);
    virtual FRAME* GetFrame();
};