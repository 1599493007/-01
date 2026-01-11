#pragma once
#include "ActionWeapon.h"  // 武器动作基类
class CAni;                // 前向声明动画类
class CEnemy1;             // 前向声明敌人1类

class CStar_damage : public CAct  // 星星伤害特效类，继承自动作基类
{
    CAni* m_Ani;    // 动画数组指针
    int m_ALen;     // 动画数组长度
    int m_curA;     // 当前动画索引（0右，1左）

public:
    CStar_damage();   // 构造函数
    ~CStar_damage();  // 析构函数
    virtual void Init();   // 初始化
    virtual void Run();    // 运行动作逻辑
    virtual void End();    // 结束动作
    virtual void SetNext(const char* key);  // 设置下一个动作
    virtual FRAME* GetFrame();  // 获取当前动画帧信息
};