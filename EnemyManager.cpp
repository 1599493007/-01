#include "EnemyManager.h"  // 包含敌人管理器头文件
#include "Enemy.h"         // 包含敌人类头文件

// 静态单例指针初始化
CEM* CEM::p;

// 构造函数
CEM::CEM()
{
    // 构造函数体为空，成员变量使用默认初始化
}

// 拷贝构造函数（私有，禁止拷贝）
CEM::CEM(const CEM& that)
{
    // 空实现，禁止拷贝
}

// 获取敌人管理器单例（静态方法）
CEM* CEM::GetEM()
{
    if (p == 0)            // 如果单例尚未创建
        p = new CEM;       // 创建新实例
    return p;              // 返回单例指针
}

// 添加敌人到管理器
void CEM::AddEnemy(CEnemy* enemy)
{
    if (enemy == 0)        // 如果传入的敌人指针为空
        return;            // 直接返回，不添加

    enemyVt.push_back(enemy);  // 将敌人指针添加到向量尾部
}

// 获取当前管理的敌人数量
int CEM::GetSize()
{
    return enemyVt.size();  // 返回向量的大小
}

// 重置遍历索引
void CEM::ReIndex()
{
    curPos = 0;  // 将当前遍历位置重置为0（从头开始遍历）
}

// 获取当前遍历到的敌人（遍历模式）
CEnemy* CEM::GetCurEnemy()
{
    int size = enemyVt.size();  // 获取敌人总数

    // 检查边界条件
    if (size <= 0 || curPos >= size)
        return 0;               // 如果没有敌人或已遍历完，返回空指针

    CEnemy* p = enemyVt[curPos];  // 获取当前索引位置的敌人
    curPos += 1;                   // 移动到下一个敌人（递增索引）
    return p;                     // 返回当前敌人指针
}

// 通过索引获取敌人（随机访问模式）
CEnemy* CEM::GetEnemy(int i)
{
    return enemyVt[i];  // 直接返回指定索引的敌人
}

// 检测矩形是否对敌人造成伤害，返回被伤害的敌人索引
int CEM::isDamage(CRect* r)
{
    CRect* r1;                 // 用于存储每个敌人的碰撞矩形
    int size = enemyVt.size(); // 获取敌人总数

    // 遍历所有敌人
    for (int i = 0; i < size; ++i)
    {
        r1 = enemyVt[i]->GetRect();  // 获取第i个敌人的碰撞矩形

        // 检测传入的矩形r是否与敌人矩形相交
        if (r1->isDetected(r))
        {
            return i;                // 返回被伤害的敌人索引
        }
    }
    return -1;  // 没有敌人被伤害，返回-1
}

// 检测矩形是否与任何敌人碰撞
bool CEM::isDetected(CRect* r)
{
    CRect* r1;                 // 用于存储每个敌人的碰撞矩形
    int size = enemyVt.size(); // 获取敌人总数

    // 遍历所有敌人
    for (int i = 0; i < size; ++i)
    {
        r1 = enemyVt[i]->GetRect();  // 获取第i个敌人的碰撞矩形

        // 检测传入的矩形r是否与敌人矩形相交
        if (r1->isDetected(r))
        {
            return true;             // 发现碰撞，返回true
        }
    }
    return false;  // 没有碰撞，返回false
}

// 运行所有敌人的逻辑（每帧调用）
void CEM::Run()
{
    int size = enemyVt.size();  // 获取敌人总数

    // 使用while风格遍历，因为可能需要在遍历中删除元素
    for (int i = 0; i < size;)
    {
        if (enemyVt[i]->isAct())  // 如果敌人处于活动状态
        {
            enemyVt[i]->Run();    // 运行敌人的逻辑
            ++i;                  // 移动到下一个敌人
        }
        else                      // 如果敌人不再活动（如死亡）
        {
            // 从向量中删除该敌人
            enemyVt.erase(enemyVt.begin() + i);
            size -= 1;            // 更新当前大小（向量大小减1）
            // 注意：这里不递增i，因为删除元素后后面的元素会前移
        }
    }
}

// 清空所有敌人（释放内存）
void CEM::ClearEnemies()
{
    // 遍历所有敌人指针
    for (size_t i = 0; i < enemyVt.size(); ++i)
    {
        delete enemyVt[i];     // 释放敌人对象内存
        enemyVt[i] = nullptr;  // 将指针置为空，防止野指针
    }

    enemyVt.clear();  // 清空向量，移除所有元素

    curPos = 0;       // 重置遍历索引
}