#include "Enemy.h"
#include "ActionEnemy.h"

// 初始化敌人（基类实现，空函数，由子类具体实现）
void CEnemy::Init()
{
}

// 每帧运行敌人的逻辑
void CEnemy::Run()
{
    if (m_curAct)              // 如果当前动作存在
        m_curAct->Run();       // 执行当前动作的Run方法

    if (m_next)                // 如果设置了下一个动作
    {
        // 在动作映射表中查找下一个动作
        std::map<const char*, CAct*>::iterator it;
        it = m_ActMap.find(m_next);
        if (it != m_ActMap.end())  // 如果找到
            m_curAct = it->second; // 切换为当前动作

        m_next = 0;                // 清空下一个动作标识
    }
}

// 结束敌人（基类实现，空函数）
void CEnemy::End()
{
}

// 设置下一个动作
void CEnemy::SetNextAct(const char* key)
{
    m_next = key;  // 保存下一个动作的名称
}

// 获取敌人的属性结构体指针
ESX* CEnemy::GetSX()
{
    return &m_sx;
}

// 获取敌人的碰撞矩形指针
CRect* CEnemy::GetRect()
{
    return &m_Rect;
}

// 获取当前帧信息（通过当前动作获取）
FRAME* CEnemy::GetFrame()
{
    return m_curAct->GetFrame();
}

// 敌人受到伤害（基类实现，空函数，由子类具体实现）
void CEnemy::Damage()
{
}

// 检查敌人是否仍处于活动状态
bool CEnemy::isAct()
{
    return m_Active;
}