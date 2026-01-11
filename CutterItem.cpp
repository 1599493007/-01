#include "CutterItem.h"
#include "CutterItem_idle.h"  // 飞镖道具待机动作

void CCutterItem::Init()  // 飞镖道具初始化
{
    m_Active = true;     // 设置为活动状态
    m_sx.speed = 0;      // 道具不移动

    CAct* act;  // 动作指针

    // 创建并添加"待机"动作（漂浮动画）
    act = new CCutterItem_idle;
    act->SetTag(this);    // 设置所属道具
    act->Init();          // 初始化动作
    m_ActMap.insert(std::pair<const char*, CAct*>("cutter_item_idle", act));  // 添加到动作映射
    m_curAct = act;       // 设置为当前动作
}

void CCutterItem::Damage()  // 道具被拾取（实际上是被销毁）
{
    m_Active = false;  // 设置为非活动状态（将被清理）
}

const char* CCutterItem::GetNextScene()
{
    return nullptr;  // 道具不切换场景
}

void CCutterItem::SetNextScene(const char* nextScene)
{
    // 道具不切换场景，空实现
}
