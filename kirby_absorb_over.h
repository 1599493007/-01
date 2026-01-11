#pragma once
#include "Action.h"
class CAni;
class CHero;

class CKirby_absorbover : public CAct        // 卡比吸收结束动作类
{
    CAni* m_Ani;
    int m_ALen;
    int m_curA;                                // 当前动画索引（0右，1左）

public:
    CKirby_absorbover();
    ~CKirby_absorbover();
    virtual void Init();
    virtual void Run();
    virtual void End();
    virtual void SetNext(const char* key);
    virtual FRAME* GetFrame();
};