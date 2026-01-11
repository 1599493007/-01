#pragma once
#include "Action.h"
class CAni;
class CHero;

class CKirby_bigflip : public CAct           // 卡比大形态翻转动作类
{
    CAni* m_Ani;
    int m_ALen;                                // 动画数组长度
    int m_curA;                                // 当前动画索引

public:
    CKirby_bigflip();
    ~CKirby_bigflip();
    virtual void Init();
    virtual void Run();
    virtual void End();
    virtual void SetNext(const char* key);
    virtual FRAME* GetFrame();
};