#pragma once
#include "ActionEnemy.h"

class CAni;

// Enemy3攻击动作类（放锁链）
class CEnemy3_Attack : public CAct
{
private:
    CAni* m_Ani;      // 动画数组指针
    int m_ALen;       // 动画数组长度
    int m_curA;       // 当前动画索引
    bool hasAttacked; // 是否已经发射锁链

public:
    CEnemy3_Attack();   // 构造函数
    ~CEnemy3_Attack();  // 析构函数

    void Init();                        // 初始化动作
    void Run();                         // 运行动作逻辑
    void End();                         // 结束动作
    void SetNext(const char* key);      // 设置下一个动作
    FRAME* GetFrame();                  // 获取当前帧信息
};

