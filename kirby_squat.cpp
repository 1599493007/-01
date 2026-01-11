#include "kirby_squat.h"
#include "kirby_idle.h"                        // 包含待机动作，用于状态切换
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "EnemyManager.h"
#include "EWManager.h"

CKirby_squat::CKirby_squat()
{
    m_Ani = 0;                               // 动画数组指针初始化为空
    m_ALen = 0;                              // 动画数组长度初始化为0
}

CKirby_squat::~CKirby_squat()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;                     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;                   // 否则删除整个动画数组
    }
}

void CKirby_squat::Init()
{
    m_curA = 0;                               // 当前动画索引（0向右，1向左）
    if (m_Ani) return;                        // 如果已初始化，直接返回

    m_ALen = 2;                               // 动画数组长度：向右和向左下蹲动画
    m_Ani = new CAni[m_ALen];                 // 动态分配动画数组
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();                      // 初始化每个动画对象

    COutput* op = COutput::GetOP();           // 获取输出管理器单例
    char str1[128];
    char str2[128];

    // 加载下蹲动作的 BMP 图像（共2帧），并生成正反两个版本
    for (int i = 0; i < 2; ++i)
    {
        sprintf_s(str1, 128, "pic\\kirby\\kirby_squat\\squat_0%d.bmp", i);
        sprintf_s(str2, 128, "kirby_squat%d", i);
        op->AddBmpAndMirror(str1, str2);      // 加载并镜像（用于向左动画）
    }

    // 为每个下蹲帧添加图片资源（右方向）
    op->AddPic("kirby_squat0", "kirby_squat0", 0, 0, 88, 35, 0x00FF00);
    op->AddPic("kirby_squat1", "kirby_squat1", 0, 0, 88, 35, 0x00FF00);

    // 为每个下蹲帧添加图片资源（左方向，镜像版本）
    op->AddPic("-kirby_squat0", "-kirby_squat0", 0, 0, 88, 35, 0x00FF00);
    op->AddPic("-kirby_squat1", "-kirby_squat1", 0, 0, 88, 35, 0x00FF00);

    // 构建向右下蹲动画序列（两帧循环）
    m_Ani[0].AddFrame("kirby_squat0", 0, -17, 40); // 第一帧持续40单位时间
    m_Ani[0].AddFrame("kirby_squat1", 0, -17, 4);  // 第二帧持续4单位时间

    // 构建向左下蹲动画序列（镜像版）
    m_Ani[1].AddFrame("-kirby_squat0", 0, -17, 40);
    m_Ani[1].AddFrame("-kirby_squat1", 0, -17, 4);
}

void CKirby_squat::Run()
{
    CGameInput* gi = CGameInput::GetGI();     // 获取输入管理器
    COutput* op = COutput::GetOP();           // 获取输出管理器
    SX* sx = m_tag->GetSX();                  // 获取角色状态
    CRect* r = m_tag->GetRect();              // 获取角色碰撞矩形
    CBM* bm = CBM::GetBM();                   // 获取障碍物管理器
    CEM* em = CEM::GetEM();                   // 获取敌人管理器
    CEWManager* ebm = CEWManager::GetEWManager(); // 获取敌人武器管理器

    // 根据角色移动方向选择动画
    if (sx->dir == DIR_RIGHT)
        m_curA = 0;                           // 向右下蹲
    else if (sx->dir == DIR_LEFT)
        m_curA = 1;                           // 向左下蹲

    m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y); // 设置动画位置
    m_Ani[m_curA].Run();                        // 运行动画

    if (m_Ani[m_curA].GetState() == A_STOP)     // 如果动画停止，重新播放
        m_Ani[m_curA].RePlay();

    // 更新角色碰撞矩形（下蹲时高度变小）
    r->SetTag(&sx->pos.x, &sx->pos.y);
    r->SetRect(0, -18, 80, 40);                // 下蹲碰撞矩形（高度减小）
    r->Update();

    // 处理方向键输入
    if (gi->GetKeyDown(_GI_K_D))               // 如果按下 D 键
    {
        sx->dir = DIR_RIGHT;                   // 方向设为向右
        sx->face = RIGHT;                      // 面向设为向右
    }
    else if (gi->GetKeyState(_GI_K_D) == _KS_UC) // 如果 D 键松开
    {
        sx->dir = DIR_IDLE;                    // 方向设为停止
    }

    if (gi->GetKeyDown(_GI_K_A))               // 如果按下 A 键
    {
        sx->dir = DIR_LEFT;                    // 方向设为向左
        sx->face = LEFT;                       // 面向设为向左
    }
    else if (gi->GetKeyState(_GI_K_A) == _KS_UC) // 如果 A 键松开
    {
        sx->dir = DIR_IDLE;                    // 方向设为停止
    }

    // 如果松开 S 键（下蹲键），切换回待机状态
    if (gi->GetKeyDown(_GI_K_S) == false)
    {
        m_tag->SetNextAct("kirby_idle");        // 切换到待机状态
        m_Ani[m_curA].RePlay();                 // 重新播放动画
    }

    // 根据移动方向重新确定动画索引
    if (sx->dir == DIR_RIGHT)
        m_curA = 0;
    else if (sx->dir == DIR_LEFT)
        m_curA = 1;

    // 惯性减速处理（面向方向）
    if (sx->face == RIGHT)                     // 如果面向右
    {
        sx->curSpeed -= sx->a * CKJ::GetKJ()->GetDeltaTime(); // 向右减速
        if (sx->curSpeed.x <= 0)
            sx->curSpeed.x = 0;                 // 速度降为0
        sx->pos.x += sx->curSpeed.x;            // 更新位置
    }
    else if (sx->face == LEFT)                 // 如果面向左
    {
        sx->curSpeed += sx->a * CKJ::GetKJ()->GetDeltaTime(); // 向左减速
        if (sx->curSpeed.x >= 0)
            sx->curSpeed.x = 0;
        sx->pos.x += sx->curSpeed.x;
    }

    // 水平碰撞检测
    r->Update();
    if (bm->isCollision(r, sx->face))          // 如果碰撞到面向方向的障碍物
    {
        sx->curSpeed.x = 0;                     // 水平速度清零
    }

    // 垂直碰撞检测（模拟重力）
    sx->pos.y += 1;                             // 模拟下落
    r->Update();
    if (bm->isCollision(r, DIR_DOWN))           // 如果碰撞到地面
    {
        sx->state = DIR_IDLE;                   // 状态设为待机
    }
    else                                        // 如果悬空
    {
        sx->state = DIR_DOWN;                   // 状态设为下落
        m_tag->SetNextAct("kirby_down");        // 切换到下落动作
        m_Ani[m_curA].RePlay();                 // 重新播放动画
    }

    // 敌人碰撞检测（如果无敌帧为0）
    if (sx->invincibleFrames <= 0 && em->isDetected(r))
    {
        sx->hp -= 1;                            // 减少生命值
        sx->invincibleFrames = 60;              // 设置无敌帧
        SetNext("kirby_damage");                // 切换到受伤动作
        m_Ani[m_curA].RePlay();                 // 重新播放动画
    }

    // 敌人武器碰撞检测（如果无敌帧为0）
    if (sx->invincibleFrames <= 0 && ebm->isDetected(r))
    {
        sx->hp -= 1;                            // 减少生命值
        sx->invincibleFrames = 60;              // 设置无敌帧
        SetNext("kirby_damage");                // 切换到受伤动作
        m_Ani[m_curA].RePlay();                 // 重新播放动画
    }
}

void CKirby_squat::End()
{
    // 清理工作（此处为空，可能由析构函数处理）
}

void CKirby_squat::SetNext(const char* key)
{
    m_tag->SetNextAct(key);                     // 设置下一个动作
}

FRAME* CKirby_squat::GetFrame()
{
    // 获取当前动画帧的详细信息
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}