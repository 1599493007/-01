#pragma once
#include "ActionItem.h"

class CAni;  // 前向声明动画类

// 飞镖道具待机动作类（漂浮动画）
class CCutterItem_idle : public CAct
{
    CAni* m_Ani;   // 动画数组指针
    int m_ALen;    // 动画数组长度
    int m_curA;    // 当前动画索引
    float floatOffset;  // 漂浮偏移量
    int floatTimer;     // 漂浮计时器

public:
    CCutterItem_idle();   // 构造函数
    ~CCutterItem_idle();  // 析构函数

    void Init();    // 初始化动作
    void Run();     // 运行动作逻辑
    void End();     // 结束动作

    void SetNext(const char* key);  // 设置下一个动作
    FRAME* GetFrame();              // 获取当前动画帧
};
