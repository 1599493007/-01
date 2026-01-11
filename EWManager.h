#pragma once                    // 防止头文件重复包含
#include <vector>               // 包含标准向量容器

// 前向声明（避免循环包含）
class CWeapon;  // 武器类前向声明
class CRect;    // 矩形类前向声明

// 敌人武器管理器类（单例模式）
// 负责管理游戏中所有敌人武器的创建、更新、碰撞检测等
class CEWManager
{
private:
    // 成员变量
    std::vector<CWeapon*> ebVt;  // 存储所有敌人武器指针的向量容器
    int curPos = 0;               // 当前遍历索引，用于顺序访问武器

    // 单例模式相关
    static CEWManager* p;        // 静态单例指针

    // 私有构造函数（单例模式）
    CEWManager();

    // 私有拷贝构造函数（禁止拷贝）
    CEWManager(const CEWManager& that);

public:
    // 静态方法：获取单例实例
    static CEWManager* GetEWManager();

    // 武器管理方法
    void AddWeapon(CWeapon* weapon);  // 添加武器到管理器
    int GetSize();                    // 获取当前武器数量
    void ReIndex();                   // 重置遍历索引（从头开始）
    CWeapon* GetCurWeapon();          // 获取当前遍历到的武器（顺序访问）

    // 碰撞检测方法
    bool isCollision(CRect* r);       // 检测矩形是否与武器碰撞，并触发伤害
    bool isDetected(CRect* r);        // 检测矩形是否与武器接触（仅检测）

    // 运行方法
    void Run();                       // 运行所有武器的逻辑（每帧调用）
};