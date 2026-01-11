#include "Weapon.h"
#include "ActionWeapon.h"

void CWeapon::Init()  // 武器初始化（基类空实现，子类覆盖）
{
}

void CWeapon::Run()  // 武器运行逻辑
{
    if (m_curAct)           // 如果当前动作存在
        m_curAct->Run();    // 运行动作

    if (m_next)             // 如果有下一个动作待切换
    {
        std::map<const char*, CAct*>::iterator it;
        it = m_ActMap.find(m_next);  // 查找动作
        if (it != m_ActMap.end())    // 如果找到
            m_curAct = it->second;   // 切换为当前动作
        m_next = 0;                  // 清空待切换动作
    }
}

void CWeapon::End()  // 武器结束（基类空实现）
{
}

void CWeapon::SetNextAct(const char* key)  // 设置下一个动作
{
    m_next = key;  // 保存动作名，在下一帧切换
}

BSX* CWeapon::GetSX()  // 获取武器状态
{
    return &m_sx;
}

CRect* CWeapon::GetRect()  // 获取碰撞矩形
{
    return &m_Rect;
}

FRAME* CWeapon::GetFrame()  // 获取当前动画帧信息
{
    return m_curAct->GetFrame();  // 委托给当前动作
}

void CWeapon::Damage()  // 武器造成伤害（基类空实现，子类覆盖）
{
}

bool CWeapon::isAct()  // 检查武器是否有效（是否处于活动状态）
{
    return m_Active;
}