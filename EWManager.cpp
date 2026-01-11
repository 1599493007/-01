#include "EWManager.h"  // 包含敌人武器管理器头文件
#include "Weapon.h"     // 包含武器类头文件

// 静态单例指针初始化
CEWManager* CEWManager::p;

// 构造函数
CEWManager::CEWManager()
{
    // 构造函数体为空，成员变量使用默认初始化
}

// 拷贝构造函数（私有，禁止拷贝）
CEWManager::CEWManager(const CEWManager& that)
{
    // 空实现，禁止拷贝
}

// 获取敌人武器管理器单例（静态方法）
CEWManager* CEWManager::GetEWManager()
{
    if (p == 0)              // 如果单例尚未创建
        p = new CEWManager;  // 创建新实例
    return p;                // 返回单例指针
}

// 添加武器到管理器
void CEWManager::AddWeapon(CWeapon* weapon)
{
    if (weapon == 0)        // 如果传入的武器指针为空
        return;             // 直接返回，不添加

    ebVt.push_back(weapon);  // 将武器指针添加到向量尾部
}

// 获取当前管理的武器数量
int CEWManager::GetSize()
{
    return ebVt.size();  // 返回向量的大小
}

// 重置遍历索引
void CEWManager::ReIndex()
{
    curPos = 0;  // 将当前遍历位置重置为0（从头开始遍历）
}

// 获取当前遍历到的武器（遍历模式）
CWeapon* CEWManager::GetCurWeapon()
{
    int size = ebVt.size();  // 获取武器总数

    // 检查边界条件
    if (size <= 0 || curPos >= size)
        return 0;               // 如果没有武器或已遍历完，返回空指针

    CWeapon* p = ebVt[curPos];  // 获取当前索引位置的武器
    curPos += 1;                // 移动到下一个武器（递增索引）
    return p;                   // 返回当前武器指针
}

// 检测矩形是否与任何敌人武器碰撞
bool CEWManager::isCollision(CRect* r)
{
    CRect* r1;                 // 用于存储每个武器的碰撞矩形
    int size = ebVt.size();    // 获取武器总数

    // 遍历所有武器
    for (int i = 0; i < size; ++i)
    {
        r1 = ebVt[i]->GetRect();  // 获取第i个武器的碰撞矩形

        // 检测传入的矩形r是否与武器矩形相交
        if (r1->isDetected(r))
        {
            ebVt[i]->Damage();    // 触发武器的伤害处理（如减少耐久度、爆炸等）
            return true;          // 发现碰撞，返回true
        }
    }
    return false;  // 没有碰撞，返回false
}

// 检测矩形是否与任何敌人武器接触（仅检测，不触发伤害）
bool CEWManager::isDetected(CRect* r)
{
    CRect* r1;                 // 用于存储每个武器的碰撞矩形
    int size = ebVt.size();    // 获取武器总数

    // 遍历所有武器
    for (int i = 0; i < size; ++i)
    {
        r1 = ebVt[i]->GetRect();  // 获取第i个武器的碰撞矩形

        // 检测传入的矩形r是否与武器矩形相交
        if (r1->isDetected(r))
        {
            return true;          // 发现接触，返回true
        }
    }
    return false;  // 没有接触，返回false
}

// 运行所有武器的逻辑（每帧调用）
void CEWManager::Run()
{
    int size = ebVt.size();  // 获取武器总数

    // 使用while风格遍历，因为可能需要在遍历中删除元素
    for (int i = 0; i < size;)
    {
        if (ebVt[i]->isAct())  // 如果武器处于活动状态（如未消失、未爆炸）
        {
            ebVt[i]->Run();    // 运行武器的逻辑（移动、更新状态等）
            ++i;               // 移动到下一个武器
        }
        else                   // 如果武器不再活动（如击中目标、超时消失）
        {
            // 从向量中删除该武器
            ebVt.erase(ebVt.begin() + i);
            size -= 1;         // 更新当前大小（向量大小减1）
            // 注意：这里不递增i，因为删除元素后后面的元素会前移
        }
    }
}