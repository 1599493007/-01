#include "ChainLink.h"
#include "ChainLink_move.h"  // 链节移动动作
#include "ChainLink_damage.h"  // 链节伤害动作

void CChainLink::Init()  // 链节武器初始化
{
    m_Active = true;     // 设置为活动状态
    m_sx.speed = 8;     // 设置移动速度（比飞镖慢）

    CAct* act;  // 动作指针

    // 创建并添加"移动"动作
    act = new CChainLink_Move;
    act->SetTag(this);    // 设置所属武器
    act->Init();          // 初始化动作
    m_ActMap.insert(std::pair<const char*, CAct*>("chainlink_move", act));  // 添加到动作映射
    m_curAct = act;       // 设置为当前动作

    // 创建并添加"伤害"动作（击中后的消失效果）
    act = new CChainLink_Damage;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("chainlink_damage", act));
}

void CChainLink::Damage()  // 链节造成伤害（实际上是被销毁）
{
    m_Active = false;  // 设置为非活动状态（将被清理）
}