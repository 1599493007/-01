#include "kirby_big_flip.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "EnemyManager.h"
#include "EWManager.h"

CKirby_bigflip::CKirby_bigflip()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_bigflip::~CKirby_bigflip()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;
        else
            delete[] m_Ani;
    }
}

void CKirby_bigflip::Init()
{
    m_curA = 0;                                 // 当前动画索引
    if (m_Ani) return;                          // 防止重复初始化

    m_ALen = 4;                                 // 动画数组长度（实际只用了前两个）
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();

    // 加载大形态行走的第13帧作为翻转动画帧
    op->AddBmpAndMirror("pic\\kirby_big\\kirby_bigwalk\\bigwalk_013.bmp", "bigwalk13");

    // 添加图片资源（右和左镜像）
    op->AddPic("bigwalk13", "bigwalk13", 0, 0, 100, 92, 0x00FF00);
    op->AddPic("-bigwalk13", "-bigwalk13", 0, 0, 100, 92, 0x00FF00);

    // 构建向右翻转动画（单帧）
    m_Ani[0].AddFrame("bigwalk13", -4, -45, 4);
    // 构建向左翻转动画（单帧，镜像）
    m_Ani[1].AddFrame("-bigwalk13", 4, -45, 4);
}

void CKirby_bigflip::Run()
{
    CGameInput* gi = CGameInput::GetGI();
    COutput* op = COutput::GetOP();
    SX* sx = m_tag->GetSX();
    CRect* r = m_tag->GetRect();
    CBM* bm = CBM::GetBM();

    // 根据方向或面向选择动画
    if (sx->dir == DIR_RIGHT)
        m_curA = 1;                             // 向右翻转
    else if (sx->dir == DIR_LEFT)
        m_curA = 0;                             // 向左翻转
    else if (sx->face == RIGHT)
        m_curA = 1;
    else if (sx->face == LEFT)
        m_curA = 0;

    m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y);
    m_Ani[m_curA].Run();

    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_Ani[m_curA].RePlay();                 // 循环播放翻转动画
    }

    // 更新碰撞矩形
    r->SetTag(&sx->pos.x, &sx->pos.y);
    r->SetRect(0, -42, 100, 88);
    r->Update();

    // 处理水平方向输入
    if (gi->GetKeyState(_GI_K_A) == _KS_DC)     // 如果A键按下
    {
        sx->dir = DIR_LEFT;
    }
    else if (gi->GetKeyState(_GI_K_D) == _KS_DC) // 如果D键按下
    {
        sx->dir = DIR_RIGHT;
    }
    // 处理键松开时的方向切换
    else if (gi->GetKeyState(_GI_K_A) == _KS_UC)
    {
        if (gi->GetKeyState(_GI_K_D) == _KS_DH) // 如果A松开且D仍按住
        {
            sx->dir = DIR_RIGHT;
        }
    }
    else if (gi->GetKeyState(_GI_K_D) == _KS_UC)
    {
        if (gi->GetKeyState(_GI_K_A) == _KS_DH) // 如果D松开且A仍按住
        {
            sx->dir = DIR_LEFT;
        }
    }
    else if (gi->GetKeyDown(_GI_K_A) == 0 && gi->GetKeyDown(_GI_K_D) == 0)
    {
        sx->dir = DIR_IDLE;                     // 如果无按键，停止移动
    }

    // 根据面向方向减速（模拟惯性停止）
    if (sx->face == RIGHT)                      // 如果面向右
    {
        sx->curSpeed -= sx->a * CKJ::GetKJ()->GetDeltaTime() * sx->big;
        if (sx->curSpeed.x <= 0)
            sx->curSpeed.x = 0;                 // 速度降为0
        sx->pos.x += sx->curSpeed.x;            // 更新位置
    }
    else if (sx->face == LEFT)                  // 如果面向左
    {
        sx->curSpeed += sx->a * CKJ::GetKJ()->GetDeltaTime() * sx->big;
        if (sx->curSpeed.x >= 0)
            sx->curSpeed.x = 0;
        sx->pos.x += sx->curSpeed.x;
    }

    // 如果速度降为0，切换回行走状态
    if (sx->curSpeed.x == 0)
    {
        m_tag->SetNextAct("kirbybig_walk");
        m_Ani[m_curA].RePlay();
    }

    // 水平碰撞检测
    r->Update();
    if (bm->isCollision(r, sx->face))
    {
        sx->curSpeed.x = 0;                     // 碰撞后速度清零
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
        sx->hp -= 1;                            // 减少生命值
        SetNext("kirby_damage");                // 切换到受伤状态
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

void CKirby_bigflip::End()
{
    // 清理工作
}

void CKirby_bigflip::SetNext(const char* key)
{
    m_tag->SetNextAct(key);
}

FRAME* CKirby_bigflip::GetFrame()
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}