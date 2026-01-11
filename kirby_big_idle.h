#pragma once
#include "Action.h"
class CAni;
class CHero;

class CKirby_bigidle : public CAct           // 卡比大形态待机动作类
{
    CAni* m_Ani;
    int m_ALen;                                // 动画数组长度
    int m_curA;                                // 当前动画索引（0右，1左）

public:
    CKirby_bigidle();
    ~CKirby_bigidle();
    virtual void Init();
    virtual void Run();
    virtual void End();
    virtual void SetNext(const char* key);
    virtual FRAME* GetFrame();
};