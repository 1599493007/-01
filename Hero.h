#pragma once                    // 防止头文件重复包含

// 方向常量定义
#define DIR_LEFT  4            // 向左方向
#define DIR_RIGHT 6            // 向右方向
#define DIR_UP    8            // 向上方向
#define DIR_DOWN  2            // 向下方向
#define DIR_IDLE  5            // 空闲方向
#define RIGHT 6                // 面向右（与DIR_RIGHT相同）
#define LEFT  4                // 面向左（与DIR_LEFT相同）

#include <map>                  // 标准映射容器
#include "Rect.h"               // 矩形类头文件
#include "Vector2.h"            // 向量类头文件

// 前向声明
class CAct;      // 行为类前向声明
struct FRAME;    // 帧结构体前向声明

// 能力类型枚举
enum AbilityType
{
    ABILITY_NONE = 0,      // 无能力
    ABILITY_CUTTER = 1,    // 飞镖能力（Cutter）
    ABILITY_BEAM = 2,      // 光束能力（Beam）
    ABILITY_STONE = 3      // 石头能力（Stone）
};

// 状态结构体：存储英雄的所有状态信息
struct SX
{
    Vector2 pos;                // 位置坐标
    int dir;                    // 当前移动方向
    int state;                  // 当前状态（站立、跳跃等）
    int face;                   // 朝向（左或右）
    Vector2 curSpeed;           // 当前速度
    Vector2 maxSpeed;           // 最大速度
    float a;                    // 加速度
    float g;                    // 重力加速度
    float big;                  // 缩放系数（大小）
    int hp;                     // 生命值
    int invincibleFrames;       // 无敌帧数（受伤后无敌时间）
    AbilityType ability;        // 当前能力类型
};

// 英雄类（单例模式）：游戏主角
class CHero
{
private:
    SX m_sx;                                  // 状态结构体实例
    std::map<const char*, CAct*> m_ActMap;    // 行为映射表（键名->行为对象）
    CAct* m_curAct;                           // 当前行为指针
    const char* m_next = 0;                   // 下一个行为键名
    CRect m_Rect;                             // 碰撞矩形
    bool m_Active;                            // 活动状态标志

    static CHero* p;                          // 静态单例指针

    // 私有构造函数（单例模式）
    CHero();

    // 私有拷贝构造函数（禁止拷贝）
    CHero(const CHero& that);

    // 存档相关
    Vector2 m_initialPos;                     // 初始位置（用于存档/重生）
    int m_initialHp;                          // 初始生命值（用于存档/重生）

public:
    // 静态方法：获取单例实例
    static CHero* GetHero();

    // 初始化函数：设置初始状态和加载所有行为
    void Init();

    // 运行函数：每帧调用，更新英雄状态
    void Run();

    // 结束函数：英雄结束时的清理工作
    void End();

    // 设置下一个行为
    void SetNextAct(const char* key);

    // 获取状态结构体指针
    SX* GetSX();

    // 获取碰撞矩形
    CRect* GetRect();

    // 获取当前帧信息
    FRAME* GetFrame();

    // 受伤处理函数
    void Damage();

    // 能力相关函数
    void SetAbility(AbilityType ability);   // 设置能力
    AbilityType GetAbility();               // 获取当前能力
    void ClearAbility();                    // 清除能力

    // 存档相关函数
    void LoadFromSave(const Vector2& position);        // 从存档加载
    void SetInitialPosition(const Vector2& pos, int hp);  // 设置初始状态
};