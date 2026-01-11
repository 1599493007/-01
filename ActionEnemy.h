#pragma once

class CAni;
class CEnemy;  // 敌人类
struct FRAME;

class CAct  // 敌人动作基类
{
protected:
    CEnemy* m_tag;  // 指向关联的敌人对象的指针

public:
    virtual void Init() = 0;
    virtual void Run() = 0;
    virtual void End() = 0;
    virtual void SetNext(const char*) = 0;
    virtual FRAME* GetFrame() = 0;

    // 设置关联的敌人对象
    void SetTag(CEnemy* tag) { m_tag = tag; }
};