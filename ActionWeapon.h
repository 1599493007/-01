#pragma once

class CAni;
class CWeapon;  // 武器类
struct FRAME;

class CAct  // 武器动作基类
{
protected:
    CWeapon* m_tag;  // 指向关联的武器对象的指针

public:
    virtual void Init() = 0;
    virtual void Run() = 0;
    virtual void End() = 0;
    virtual void SetNext(const char*) = 0;
    virtual FRAME* GetFrame() = 0;

    // 设置关联的武器对象
    void SetTag(CWeapon* tag) { m_tag = tag; }
};