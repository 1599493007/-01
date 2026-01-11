#pragma once
#include "Action.h"

class CAni;  // 前向声明动画类

// 卡比飞镖攻击动作类
class CKirby_cutter_attack : public CAct
{
    CAni* m_Ani;   // 动画数组指针
    int m_ALen;    // 动画数组长度
    int m_curA;    // 当前动画索引（0=向右，1=向左）
    bool hasAttacked;    // 是否已经发射飞镖

public:
    CKirby_cutter_attack();   // 构造函数
    ~CKirby_cutter_attack();  // 析构函数

    void Init();    // 初始化动作
    void Run();     // 运行动作逻辑
    void End();     // 结束动作

    void SetNext(const char* key);  // 设置下一个动作
    FRAME* GetFrame();              // 获取当前动画帧
};
