#pragma once                    // 防止头文件重复包含
#include <vector>               // 包含标准向量容器

// 前向声明（避免循环包含）
class CRect;  // 矩形类前向声明
class CEnemy; // 敌人类前向声明

// 敌人管理器类（单例模式）
// 负责管理游戏中所有敌人的创建、更新、碰撞检测等
class CEM
{
private:
    // 成员变量
    std::vector<CEnemy*> enemyVt;  // 存储所有敌人指针的向量容器
    int curPos = 0;                 // 当前遍历索引，用于顺序访问敌人

    // 单例模式相关
    static CEM* p;                  // 静态单例指针

    // 私有构造函数（单例模式）
    CEM();

    // 私有拷贝构造函数（禁止拷贝）
    CEM(const CEM& that);

public:
    // 静态方法：获取单例实例
    static CEM* GetEM();

    // 敌人管理方法
    void AddEnemy(CEnemy* enemy);   // 添加敌人到管理器
    int GetSize();                  // 获取当前敌人数量
    void ReIndex();                 // 重置遍历索引（从头开始）
    CEnemy* GetCurEnemy();          // 获取当前遍历到的敌人（顺序访问）
    CEnemy* GetEnemy(int i);        // 通过索引获取敌人（随机访问）

    // 碰撞检测方法
    int isDamage(CRect* r);         // 检测矩形是否伤害敌人，返回敌人索引
    bool isDetected(CRect* r);      // 检测矩形是否与任何敌人碰撞

    // 运行方法
    void Run();                     // 运行所有敌人的逻辑（每帧调用）
    void ClearEnemies();            // 清空所有敌人并释放内存
};