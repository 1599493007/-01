#pragma once
#include "ActionWeapon.h"

class CAni;  // 前向声明动画类

// 飞镖移动动作类
class CDart_move : public CAct
{
    CAni* m_Ani;   // 动画数组指针
    int m_ALen;    // 动画数组长度
    int m_curA;    // 当前动画索引（0=向右，1=向左）
    float startx;  // 起始位置（用于距离限制）
    bool once;     // 标志：是否已初始化方向

public:
    CDart_move();   // 构造函数
    ~CDart_move();  // 析构函数

    void Init();    // 初始化动作
    void Run();     // 运行动作逻辑
    void End();     // 结束动作

    void SetNext(const char* key);  // 设置下一个动作
    FRAME* GetFrame();              // 获取当前动画帧
};
