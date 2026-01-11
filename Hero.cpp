#include "Hero.h"                // 英雄类头文件
#include "kirby_idle.h"          // 站立动画行为
#include "kirby_walk.h"          // 行走动画行为
#include "kirby_squat.h"         // 下蹲动画行为
#include "kirby_jump_up.h"       // 起跳动画行为
#include "kirby_jump_flip.h"     // 跳跃翻转动画行为
#include "kirby_jump_down.h"     // 下落动画行为
#include "kirby_flip.h"          // 翻转动画行为
#include "kirby_absorb.h"        // 吸收动画行为
#include "kirby_absorb_over.h"   // 吸收结束动画行为
#include "kirby_eat.h"           // 吃动画行为
#include "kirby_swallow.h"       // 吞咽动画行为
#include "kirby_spit.h"          // 吐出动画行为
#include "kirby_big_idle.h"      // 变大站立动画行为
#include "kirby_big_walk.h"      // 变大街行动画行为
#include "kirby_big_flip.h"      // 变大翻转动画行为
#include "kirby_big_jumpup.h"    // 变大起跳动画行为
#include "kirby_big_down.h"      // 变大街下落动画行为
#include "kirby_big_downend.h"   // 变大街下落结束动画行为
#include "kirby_airstart.h"      // 空中开始动画行为
#include "kirby_air.h"           // 空中动画行为
#include "kirby_airend.h"        // 空中结束动画行为
#include "kirby_damage.h"        // 受伤动画行为
#include "kirby_death.h"         // 死亡动画行为
#include "kirby_cutter_attack.h" // 飞镖攻击动画行为

// 静态单例指针初始化
CHero * CHero::p = nullptr;

// 构造函数：初始化英雄的初始状态
CHero::CHero()
{
    // 设置初始位置和生命值（可能用于存档/读档）
    m_initialPos = Vector2(100, 608);  // 初始位置 (100, 608)
    m_initialHp = 6;                   // 初始生命值
}

// 拷贝构造函数（私有，禁止拷贝）
CHero::CHero(const CHero& that)
{
    // 空实现，禁止拷贝
}

// 获取英雄单例（静态方法）
CHero* CHero::GetHero()
{
    if (p == nullptr)      // 如果单例尚未创建
        p = new CHero;     // 创建新实例
    return p;              // 返回单例指针
}

// 初始化函数：设置英雄初始状态和加载所有行为
void CHero::Init()
{
    m_Active = true;                  // 设置为活动状态
    
    // 初始化状态结构体
    m_sx.dir = DIR_IDLE;              // 初始方向：空闲
    m_sx.state = DIR_DOWN;            // 初始状态：向下（站在地面上）
    m_sx.face = RIGHT;                // 初始朝向：向右
    
    // 物理属性
    m_sx.maxSpeed.x = 8;              // 水平最大速度
    m_sx.maxSpeed.y = 20;             // 垂直最大速度
    m_sx.curSpeed.x = 0;              // 当前水平速度
    m_sx.curSpeed.y = 20;             // 当前垂直速度
    m_sx.big = 0.8;                   // 缩放系数（可能是大小或碰撞框）
    m_sx.a = 24;                      // 加速度
    m_sx.g = 30;                      // 重力加速度
    
    // 游戏属性
    m_sx.invincibleFrames = 0;        // 无敌帧数（受伤后无敌时间）
    m_sx.hp = 6;                      // 当前生命值
    m_sx.ability = ABILITY_NONE;      // 初始无能力

    // 创建并初始化所有行为状态
    
    // 站立状态
    CAct* act = new CKirby_idle;      // 创建站立行为对象
    act->SetTag(this);                // 设置行为关联的英雄对象
    act->Init();                      // 初始化行为
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_idle", act));  // 添加到行为映射表
    m_curAct = act;                   // 设置当前行为为站立

    // 行走状态
    act = new CKirby_walk;            // 创建行走行为对象
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_walk", act));

    // 下蹲状态
    act = new CKirby_squat;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_squat", act));

    // 起跳状态
    act = new CKirby_jumpup;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_jump_up", act));

    // 跳跃翻转状态
    act = new CKirby_jumpflip;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_jump_flip", act));

    // 下落状态
    act = new CKirby_down;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_down", act));

    // 翻转状态
    act = new CKirby_flip;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_flip", act));

    // 吸收状态
    act = new CKirby_absorb;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_absorb", act));

    // 吸收结束状态
    act = new CKirby_absorbover;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_absorbover", act));

    // 吃状态
    act = new CKirby_eat;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_eat", act));

    // 吞咽状态
    act = new CKirby_swallow;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_swallow", act));

    // 吐出状态
    act = new CKirby_spit;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_spit", act));

    // 变大站立状态
    act = new CKirby_bigidle;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirbybig_idle", act));

    // 变大街行状态
    act = new CKirby_bigwalk;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirbybig_walk", act));

    // 变大翻转状态
    act = new CKirby_bigflip;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirbybig_flip", act));

    // 变大起跳状态
    act = new CKirby_bigjumpup;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirbybig_jumpup", act));

    // 变大街下落状态
    act = new CKirby_bigdown;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirbybig_down", act));

    // 变大街下落结束状态
    act = new CKirby_bigdownend;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirbybig_downend", act));

    // 空中开始状态
    act = new CKirby_airstart;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_airstart", act));

    // 空中状态
    act = new CKirby_air;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_air", act));

    // 空中结束状态
    act = new CKirby_airend;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_airend", act));

    // 受伤状态
    act = new CKirby_damage;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_damage", act));

    // 死亡状态
    act = new CKirby_death;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_death", act));

    // 飞镖攻击状态（Cutter能力）
    act = new CKirby_cutter_attack;
    act->SetTag(this);
    act->Init();
    m_ActMap.insert(std::pair<const char*, CAct*>("kirby_cutter_attack", act));
}

// 运行函数：每帧调用，更新英雄状态
void CHero::Run()
{
    // 更新无敌帧计数器
    if (m_sx.invincibleFrames > 0)
        m_sx.invincibleFrames--;  // 每帧减少无敌帧数

    // 运行当前行为
    if (m_curAct)
        m_curAct->Run();
    
    // 检查是否有下一个行为需要切换
    if (m_next)
    {
        // 在行为映射表中查找下一个行为
        std::map<const char*, CAct*>::iterator it;
        it = m_ActMap.find(m_next);
        if (it != m_ActMap.end())  // 如果找到
            m_curAct = it->second;  // 切换到新的行为
        
        m_next = nullptr;  // 重置下一个行为指针
    }
}

// 结束函数：英雄结束时的清理工作
void CHero::End()
{
    // 当前为空实现，可根据需要添加清理代码
}

// 设置下一个行为
void CHero::SetNextAct(const char* key)
{
    m_next = key;  // 设置下一个行为键名
}

// 获取状态结构体指针
SX* CHero::GetSX()
{
    return &m_sx;  // 返回状态结构体的指针
}

// 获取碰撞矩形
CRect* CHero::GetRect()
{
    return &m_Rect;  // 返回碰撞矩形的引用
}

// 获取当前帧信息
FRAME* CHero::GetFrame()
{
    return m_curAct->GetFrame();  // 从当前行为获取帧信息
}

// 受伤处理函数
void CHero::Damage()
{
    m_Active = false;  // 设置为非活动状态（可能表示死亡或失效）
}

// 从存档加载英雄状态
void CHero::LoadFromSave(const Vector2& position)
{
    m_sx.pos = position;          // 设置位置
    m_sx.invincibleFrames = 0;    // 重置无敌帧
    m_Active = true;              // 设置为活动状态
}

// 设置初始位置和生命值（用于关卡开始或重生）
void CHero::SetInitialPosition(const Vector2& pos, int hp)
{
    m_initialPos = pos;  // 保存初始位置
    m_initialHp = hp;    // 保存初始生命值
}

// 设置能力
void CHero::SetAbility(AbilityType ability)
{
    m_sx.ability = ability;  // 设置当前能力类型
}

// 获取当前能力
AbilityType CHero::GetAbility()
{
    return m_sx.ability;  // 返回当前能力类型
}

// 清除能力
void CHero::ClearAbility()
{
    m_sx.ability = ABILITY_NONE;  // 清除能力，恢复为无能力状态
}