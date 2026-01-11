#pragma once
#include "ActionWeapon.h"

class CAni;
class CEnemy1;

// 空气武器移动动作类
class CAir_move : public CAct
{
    CAni* m_Ani;    // 动画数组
    int m_ALen;     // 动画数组长度
    int m_curA;     // 当前动画索引

    bool once;      // 是否首次执行，用于初始化方向
    float startx;   // 起始X坐标，用于计算移动距离

public:
    CAir_move();
    ~CAir_move();
    virtual void Init();
    virtual void Run();
    virtual void End();
    virtual void SetNext(const char* key);
    virtual FRAME* GetFrame();
};