#include "Air.h"
#include "Air_move.h"
#include "Air_damage.h"

// 初始化空气武器
void CAir::Init()
{
    m_Active = true;          // 设置为激活状态
    m_sx.speed = 20;          // 设置移动速度

    CAct* act;
    // 创建移动动作并初始化
    act = new CAir_move;
    act->SetTag(this);        // 关联当前武器对象
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("air_move", act));  // 加入动作映射表
    m_curAct = act;           // 设置为当前动作

    // 创建受伤害动作并初始化
    act = new CAir_damage;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("air_damage", act));
}

// 处理武器受伤害逻辑
void CAir::Damage()
{
    m_Active = false;  // 设置为非激活状态
}