#pragma once
#include "Action.h"                            // 动作基类
class CAni;                                    // 前向声明动画类
class CHero;                                   // 前向声明英雄类

class CKirby_eat : public CAct                // 卡比进食动作类，继承自动作基类
{
    CAni* m_Ani;                               // 动画数组指针
    int m_ALen;                                // 动画数组长度
    int m_curA;                                // 当前动画索引（0右，1左）

public:
    CKirby_eat();                              // 构造函数
    ~CKirby_eat();                             // 析构函数
    virtual void Init();                       // 初始化动作（加载资源）
    virtual void Run();                        // 运行动作逻辑
    virtual void End();                        // 结束动作（清理）
    virtual void SetNext(const char* key);     // 设置下一个动作
    virtual FRAME* GetFrame();                 // 获取当前动画帧信息
};