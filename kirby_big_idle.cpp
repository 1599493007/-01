#include "kirby_big_idle.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "HWManager.h"                         // 英雄武器管理器
#include "Weapon.h"                            // 武器基类
#include "Star.h"                              // 星星武器类
#include "EnemyManager.h"
#include "EWManager.h"

CKirby_bigidle::CKirby_bigidle()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_bigidle::~CKirby_bigidle()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;
        else
            delete[] m_Ani;
    }
}

void CKirby_bigidle::Init()
{
    m_curA = 0;                                 // 当前动画索引
    if (m_Ani) return;                          // 防止重复初始化

    m_ALen = 2;                                 // 两个动画：向右和向左待机
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载大形态待机动画帧
    for (int i = 0; i < 2; ++i)
    {
        sprintf_s(str1, 128, "pic\\kb_big\\kb_bigidle\\bigidle_0%d.bmp", i);
        sprintf_s(str2, 128, "bigidle%d", i);
        op->AddBmpAndMirror(str1, str2);
    }

    // 添加图片资源（右方向）
    op->AddPic("bigidle0", "bigidle0", 0, 0, 100, 88, 0x00FF00);
    op->AddPic("bigidle1", "bigidle1", 0, 0, 100, 88, 0x00FF00);

    // 添加图片资源（左方向，镜像）
    op->AddPic("-bigidle0", "-bigidle0", 0, 0, 100, 88, 0x00FF00);
    op->AddPic("-bigidle1", "-bigidle1", 0, 0, 100, 88, 0x00FF00);

    // 构建向右待机动画（两帧循环）
    m_Ani[0].AddFrame("bigidle0", 0, -43, 40);   // 第一帧持续40单位时间
    m_Ani[0].AddFrame("bigidle1", 0, -43, 4);    // 第二帧持续4单位时间

    // 构建向左待机动画（镜像版）
    m_Ani[1].AddFrame("-bigidle0", 0, -43, 40);
    m_Ani[1].AddFrame("-bigidle1", 0, -43, 4);
}

void CKirby_bigidle::Run()
{
    CGameInput* gi = CGameInput::GetGI();
    COutput* op = COutput::GetOP();
    SX* sx = m_tag->GetSX();
    CRect* r = m_tag->GetRect();
    CBM* bm = CBM::GetBM();

    // 根据方向或面向选择动画
    if (sx->dir == DIR_RIGHT)
        m_curA = 0;
    else if (sx->dir == DIR_LEFT)
        m_curA = 1;
    else if (sx->face == RIGHT)
        m_curA = 0;
    else if (sx->face == LEFT)
        m_curA = 1;

    m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y);
    m_Ani[m_curA].Run();

    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_Ani[m_curA].RePlay();                 // 循环播放待机动画
    }

    // 更新碰撞矩形
    r->SetTag(&sx->pos.x, &sx->pos.y);
    r->SetRect(0, -42, 100, 88);
    r->Update();

    // 处理输入：方向键
    if (gi->GetKeyDown(_GI_K_D))
    {
        sx->dir = DIR_RIGHT;
    }
    if (gi->GetKeyDown(_GI_K_A))
    {
        sx->dir = DIR_LEFT;
    }

    // 处理输入：J键（吐星星攻击）
    if (gi->GetKeyDown(_GI_K_J))
    {
        m_tag->SetNextAct("kirby_spit");        // 切换到吐动作
        m_Ani[m_curA].RePlay();

        // 创建星星武器并添加到武器管理器
        CHWManager* hbm = CHWManager::GetHWManager();
        CWeapon* star = new CStar;              // 创建星星武器
        BSX* ssx = star->GetSX();               // 获取武器状态
        ssx->pos = sx->pos;                     // 武器初始位置与角色相同
        star->Init();                           // 初始化武器
        if (sx->face == RIGHT)
            ssx->pos.x += 50;                   // 如果面向右，武器位置向右偏移
        else
            ssx->pos.x -= 50;                   // 如果面向左，武器位置向左偏移
        hbm->AddWeapon(star);                   // 将武器添加到管理器
    }

    // 处理输入：S键（吞咽动作）
    if (gi->GetKeyDown(_GI_K_S))
    {
        m_tag->SetNextAct("kirby_swallow");
        m_Ani[m_curA].RePlay();
    }

    // 处理输入：K键（跳跃）
    if (gi->GetKeyDown(_GI_K_K))
    {
        sx->state = DIR_UP;                     // 状态设为向上（跳跃）
    }

    // 状态切换逻辑
    if (sx->dir == DIR_RIGHT && sx->state == DIR_IDLE)
    {
        m_tag->SetNextAct("kirbybig_walk");     // 如果向右移动且在地面，切换到行走
        m_Ani[m_curA].RePlay();
    }
    if (sx->dir == DIR_LEFT && sx->state == DIR_IDLE)
    {
        m_tag->SetNextAct("kirbybig_walk");     // 如果向左移动且在地面，切换到行走
        m_Ani[m_curA].RePlay();
    }
    if (sx->state == DIR_UP)                    // 如果跳跃状态
    {
        m_tag->SetNextAct("kirbybig_jumpup");   // 切换到跳跃上升
        m_Ani[m_curA].RePlay();
    }

    // 如果无方向输入且在地面，重置速度
    if (sx->dir == DIR_IDLE && sx->state == DIR_IDLE)
    {
        sx->curSpeed.x = 0;
        sx->curSpeed.y = sx->maxSpeed.y;        // 重置垂直速度为最大值
    }

    // 水平碰撞检测
    r->Update();
    if (bm->isCollision(r, sx->dir))
    {
        sx->curSpeed.x = 0;
        sx->dir = 5;                            // 方向设为无意义值
    }

    // 垂直碰撞检测（模拟重力）
    sx->pos.y += 1;
    r->Update();
    if (bm->isCollision(r, DIR_DOWN))
    {
        sx->state = DIR_IDLE;                   // 落地
    }
    else
    {
        sx->state = DIR_DOWN;                   // 悬空
        m_tag->SetNextAct("kirbybig_down");     // 切换到下落状态
        m_Ani[m_curA].RePlay();
    }

    // 敌人碰撞检测
    CEM* em = CEM::GetEM();
    if (em->isDetected(r))
    {
        sx->hp -= 1;
        SetNext("kirby_damage");
        m_Ani[m_curA].RePlay();
    }

    // 敌人武器碰撞检测
    CEWManager* ebm = CEWManager::GetEWManager();
    if (ebm->isDetected(r))
    {
        sx->hp -= 1;
        SetNext("kirby_damage");
        m_Ani[m_curA].RePlay();
    }
}

void CKirby_bigidle::End()
{
    // 清理工作
}

void CKirby_bigidle::SetNext(const char* key)
{
    m_tag->SetNextAct(key);
}

FRAME* CKirby_bigidle::GetFrame()
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}