#pragma once                    // ��ֹͷ�ļ��ظ�����
#include "ActionEnemy.h"        // ����������Ϊ����ͷ�ļ�

class CAni;                     // ǰ�����������ࣨ����ѭ��������
class CEnemy3;                  // ǰ����������3��

// 敌人3移动行为类
// 继承自CAct（行为基类），实现敌人3的巡逻移动逻辑
class CEnemy3_Move : public CAct
{
private:
    CAni* m_Ani;    // 动画数组指针，存储向左和向右的动画对象
    int m_ALen;     // 动画数组长度（通常为2：左和右）
    int m_curA;     // 当前使用的动画索引（0=向左，1=向右）
    int attackCooldown;  // 攻击冷却计数器

public:
    // 构造函数
    CEnemy3_Move();

    // 析构函数
    ~CEnemy3_Move();

    // 初始化：加载图像资源并设置动画
    virtual void Init();

    // 运行函数：每帧调用，处理敌人的移动逻辑
    virtual void Run();

    // 结束：行为结束时的清理工作
    virtual void End();

    // 设置下一个行为
    virtual void SetNext(const char* key);

    // 获取当前帧信息
    virtual FRAME* GetFrame();
};