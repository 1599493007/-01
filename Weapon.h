#pragma once

// 方向宏定义
#define DIR_LEFT  4  // 向左
#define DIR_RIGHT 6  // 向右
#define DIR_UP    8  // 向上
#define DIR_DOWN  2  // 向下
#define DIR_IDLE  5  // 停止

// 面向宏定义
#define RIGHT 6  // 向右
#define LEFT  4  // 向左

#include <map>
#include "Rect.h"
#include "Vector2.h"
class CAct;          // 前向声明动作类
struct FRAME;        // 前向声明帧结构

// 武器属性结构体
struct BSX
{
    Vector2 pos;   // 位置
    int dir;       // 方向 4左 6右 5不动
    int speed;     // 移动速度
};

class CWeapon  // 武器基类
{
protected:
    BSX m_sx;                                  // 武器属性
    std::map<const char*, CAct*> m_ActMap;     // 动作映射表（动作名 -> 动作对象）
    CAct* m_curAct;                            // 当前执行的动作
    const char* m_next = 0;                    // 下一个要切换的动作名
    CRect m_Rect;                              // 碰撞矩形
    bool m_Active;                             // 是否有效（是否处于活动状态）

public:
    virtual void Init();                       // 初始化武器（虚函数，子类覆盖）
    void Run();                                // 运行武器逻辑
    void End();                                // 结束武器（清理）

    void SetNextAct(const char* key);          // 设置下一个动作
    BSX* GetSX();                              // 获取武器属性
    CRect* GetRect();                          // 获取碰撞矩形
    FRAME* GetFrame();                         // 获取当前动画帧

    virtual void Damage();                     // 造成伤害（虚函数，子类覆盖）
    bool isAct();                              // 检查武器是否有效
};