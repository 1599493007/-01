#include "Star.h"
#include "Star_move.h"    // 星星移动动作
#include "Star_damage.h"  // 星星伤害动作

void CStar::Init()  // 星星武器初始化
{
    m_Active = true;     // 设置为活动状态
    m_sx.speed = 20;     // 设置移动速度

    CAct* act;  // 动作指针

    // 创建并添加"移动"动作
    act = new CStar_move;
    act->SetTag(this);    // 设置所属武器
    act->Init();          // 初始化动作
    m_ActMap.insert(std::pair<const char*, CAct*>("star_move", act));  // 添加到动作映射
    m_curAct = act;       // 设置为当前动作

    // 创建并添加"伤害"动作（击中后的爆炸效果）
    act = new CStar_damage;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("star_damage", act));
}

void CStar::Damage()  // 星星造成伤害（实际上是被销毁）
{
    m_Active = false;  // 设置为非活动状态（将被清理）
}