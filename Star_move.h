#pragma once
#include "ActionWeapon.h"  // 武器动作基类
class CAni;                // 前向声明动画类
class CEnemy1;             // 前向声明敌人1类

class CStar_move : public CAct  // 星星移动动作类，继承自动作基类
{
    CAni* m_Ani;    // 动画数组指针
    int m_ALen;     // 动画数组长度
    int m_curA;     // 当前动画索引（0右，1左）

    bool once;      // 标志：是否已初始化方向（只执行一次）
    float startx;   // 起始x坐标（用于距离限制）

public:
    CStar_move();   // 构造函数
    ~CStar_move();  // 析构函数
    virtual void Init();   // 初始化
    virtual void Run();    // 运行动作逻辑
    virtual void End();    // 结束动作
    virtual void SetNext(const char* key);  // 设置下一个动作
    virtual FRAME* GetFrame();  // 获取当前动画帧信息
};