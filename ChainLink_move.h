#pragma once
#include "ActionWeapon.h"

class CAni;

// 链节移动动作类
class CChainLink_Move : public CAct
{
private:
    CAni* m_Ani;      // 动画数组指针
    int m_ALen;       // 动画数组长度
    int m_curA;       // 当前动画索引
    float m_distance;   // 飞行距离计数器
    float m_startX;    // 起始X位置

public:
    CChainLink_Move();    // 构造函数
    ~CChainLink_Move();   // 析构函数

    void Init();                        // 初始化动作
    void Run();                         // 运行动作逻辑
    void End();                         // 结束动作
    void SetNext(const char* key);      // 设置下一个动作
    FRAME* GetFrame();                  // 获取当前帧信息
};