#include "CutterItem_idle.h"
#include "GameOutPut.h"
#include "Animation.h"
#include "Item.h"
#include "Hero.h"
#include "KJ.h"
#include <math.h>

CCutterItem_idle::CCutterItem_idle()  // 构造函数
{
    m_Ani = 0;   // 动画数组指针初始化为空
    m_ALen = 0;  // 动画数组长度初始化为0
    floatOffset = 0.0f;  // 漂浮偏移量初始化
    floatTimer = 0;      // 漂浮计时器初始化
}

CCutterItem_idle::~CCutterItem_idle()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CCutterItem_idle::Init()  // 初始化待机动作
{
    m_curA = 0;  // 当前动画索引
    if (m_Ani) return;  // 如果已初始化，直接返回

    m_ALen = 1;  // 只有一个动画（飞镖图标）
    m_Ani = new CAni[m_ALen];
    m_Ani[0].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载飞镖道具图标（使用sir kibble的飞镖素材第一帧作为图标）
    sprintf_s(str1, 128, "pic\\enemy\\sir kibble\\attack_texiao_00.bmp");
    sprintf_s(str2, 128, "cutter_item_icon");
    op->AddBmpAndMirror(str1, str2);

    // 添加道具图标图片资源
    op->AddPic("cutter_item_icon", "cutter_item_icon", 0, 0, 68, 60, 0x00FF00);

    // 构建待机动画（单帧，持续显示）
    m_Ani[0].AddFrame("cutter_item_icon", 0, -30, 999);  // 持续显示

    // 重新播放动画
    m_Ani[0].RePlay();
}

void CCutterItem_idle::Run()  // 运行待机逻辑
{
    COutput* op = COutput::GetOP();
    ISX* isx = m_tag->GetSX();    // 获取道具状态
    CRect* r = m_tag->GetRect();  // 获取道具碰撞矩形

    // 计算漂浮效果（上下浮动）
    floatTimer++;
    floatOffset = sin(floatTimer * 0.1f) * 5.0f;  // 正弦波浮动，振幅5像素

    // 设置动画位置（加上漂浮偏移）
    m_Ani[m_curA].SetPos(isx->pos.x, isx->pos.y + floatOffset);
    m_Ani[m_curA].Run();  // 运行动画

    if (m_Ani[m_curA].GetState() == A_STOP)  // 如果动画停止，重新播放
    {
        m_Ani[m_curA].RePlay();
    }

    // 更新道具碰撞矩形
    r->SetTag(&isx->pos.x, &isx->pos.y);
    r->SetRect(0, -30, 60, 60);   // 设置碰撞范围
    r->Update();

    // 检测玩家是否拾取
    CHero* hero = CHero::GetHero();
    CRect* heroRect = hero->GetRect();
    
    if (heroRect->isDetected(r))  // 如果玩家碰到道具
    {
        // 给玩家飞镖能力
        hero->SetAbility(ABILITY_CUTTER);
        
        // 销毁道具
        m_tag->Damage();
    }
}

void CCutterItem_idle::End()  // 结束动作
{
    // 清理工作
}

void CCutterItem_idle::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CCutterItem_idle::GetFrame()  // 获取当前动画帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
