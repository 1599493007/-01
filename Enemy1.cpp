#include "Enemy1.h"
#include "Enemy1_move.h"
#include "Enemy1_damageA.h"
#include "Enemy1_damageB.h"

// 初始化Enemy1（具体敌人类型）
void CEnemy1::Init()
{
    m_Active = true;           // 设置为活动状态
    m_sx.dir = DIR_LEFT;       // 初始方向向左
    m_sx.state = DIR_DOWN;     // 初始状态为下落
    m_sx.face = DIR_IDLE;      // 初始面向为闲置
    m_sx.maxSpeed.x = 5;       // X轴最大速度
    m_sx.maxSpeed.y = 20;      // Y轴最大速度
    m_sx.curSpeed.x = 0;       // 当前X轴速度为0
    m_sx.curSpeed.y = 20;      // 当前Y轴速度
    m_sx.a = 24;               // 水平加速度
    m_sx.g = 300;              // 重力加速度
    m_sx.hp = 2;               // 生命值为2

    CAct* act;

    // 初始化移动动作
    act = new CEnemy1_Move;
    act->SetTag(this);         // 关联当前敌人对象
    act->Init();               // 初始化动作
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy1_move", act));
    m_curAct = act;            // 设置为当前动作

    // 初始化伤害类型A动作
    act = new CEnemy1_DamageA;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy1_damageA", act));

    // 初始化伤害类型B动作
    act = new CEnemy1_DamageB;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("enemy1_damageB", act));
}

// Enemy1受到伤害
void CEnemy1::Damage()
{
    m_Active = false;  // 设置为非活动状态
}