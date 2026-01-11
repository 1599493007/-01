#pragma once

class CAni;
class CItem;  // 物品类
struct FRAME;

class CAct  // 物品动作基类
{
protected:
    CItem* m_tag;  // 指向关联的物品对象的指针

public:
    virtual void Init() = 0;
    virtual void Run() = 0;
    virtual void End() = 0;
    virtual void SetNext(const char*) = 0;
    virtual FRAME* GetFrame() = 0;

    // 设置关联的物品对象
    void SetTag(CItem* tag) { m_tag = tag; }
};