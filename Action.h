#pragma once  // 防止头文件重复包含

// 前置声明，避免包含整个头文件，提高编译速度
class CAni;        // 动画类
class CHero;       // 英雄类
struct FRAME;      // 动画帧结构体

class CAct  // 动作基类（抽象类）
{
protected:
    CHero* m_tag;  // 指向关联的英雄对象的指针

public:
    // 纯虚函数，必须在派生类中实现
    virtual void Init() = 0;            // 初始化动作
    virtual void Run() = 0;             // 执行动作逻辑
    virtual void End() = 0;             // 结束动作
    virtual void SetNext(const char*) = 0;  // 设置下一个动作的名称
    virtual FRAME* GetFrame() = 0;      // 获取当前帧信息

    // 设置关联的英雄对象
    void SetTag(CHero* tag) { m_tag = tag; }
};