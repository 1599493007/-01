#include "Star_move.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"
#include "EnemyManager.h"

CStar_move::CStar_move()  // 构造函数
{
    m_Ani = 0;    // 动画数组指针初始化为空
    m_ALen = 0;   // 动画数组长度初始化为0
}

CStar_move::~CStar_move()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CStar_move::Init()  // 初始化移动动作
{
    BSX* bsx = m_tag->GetSX();  // 获取武器状态
    startx = bsx->pos.x;        // 记录起始位置（用于距离限制）
    once = true;                // 标志：是否已初始化方向
    m_curA = 0;                 // 当前动画索引
    if (m_Ani) return;          // 如果已初始化，直接返回

    m_ALen = 2;  // 两个动画：向右和向左移动
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载星星移动动画的 BMP 图像（共4帧）
    for (int i = 0; i < 4; ++i)
    {
        sprintf_s(str1, 128, "pic\\kirby_big\\kirby_spit\\star_0%d.bmp", i);
        sprintf_s(str2, 128, "star%d", i);
        op->AddBmpAndMirror(str1, str2);  // 加载并生成镜像版本
    }

    // 添加右方向移动图片资源
    op->AddPic("star0", "star0", 0, 0, 88, 84, 0x00FF00);
    op->AddPic("star1", "star1", 0, 0, 92, 96, 0x00FF00);
    op->AddPic("star2", "star2", 0, 0, 88, 84, 0x00FF00);
    op->AddPic("star3", "star3", 0, 0, 92, 96, 0x00FF00);

    // 添加左方向移动图片资源（镜像）
    op->AddPic("-star0", "-star0", 0, 0, 88, 84, 0x00FF00);
    op->AddPic("-star1", "-star1", 0, 0, 92, 96, 0x00FF00);
    op->AddPic("-star2", "-star2", 0, 0, 88, 84, 0x00FF00);
    op->AddPic("-star3", "-star3", 0, 0, 92, 96, 0x00FF00);

    // 构建向右移动动画序列（4帧循环）
    m_Ani[0].AddFrame("star0", -2, -41, 4);  // 帧名，x偏移，y偏移，持续时间
    m_Ani[0].AddFrame("star1", 2, -44, 4);
    m_Ani[0].AddFrame("star2", 0, -41, 4);
    m_Ani[0].AddFrame("star3", 0, -44, 4);

    // 构建向左移动动画序列（镜像版）
    m_Ani[1].AddFrame("-star0", 2, -41, 4);
    m_Ani[1].AddFrame("-star1", -2, -44, 4);
    m_Ani[1].AddFrame("-star2", 0, -41, 4);
    m_Ani[1].AddFrame("-star3", 0, -44, 4);
}

void CStar_move::Run()  // 运行移动逻辑
{
    COutput* op = COutput::GetOP();
    CRect* r = m_tag->GetRect();    // 获取武器碰撞矩形
    BSX* bsx = m_tag->GetSX();      // 获取武器状态

    CHero* hero = CHero::GetHero(); // 获取英雄
    SX* hsx = hero->GetSX();

    // 初始化方向（只执行一次）
    if (once)
    {
        if (hsx->face == RIGHT)  // 如果英雄面向右
        {
            m_curA = 0;     // 使用向右动画
            bsx->dir = RIGHT;  // 武器方向设为右
        }
        else if (hsx->face == LEFT)  // 如果英雄面向左
        {
            m_curA = 1;     // 使用向左动画
            bsx->dir = LEFT;   // 武器方向设为左
        }
        once = false;  // 标记已初始化
    }

    m_Ani[m_curA].SetPos(bsx->pos.x, bsx->pos.y);  // 设置动画位置
    m_Ani[m_curA].Run();  // 运行动画

    if (m_Ani[m_curA].GetState() == A_STOP)  // 如果动画停止，重新播放
    {
        m_Ani[m_curA].RePlay();
    }

    // 更新碰撞矩形（根据方向调整位置）
    r->SetTag(&bsx->pos.x, &bsx->pos.y);
    if (bsx->dir == RIGHT)  // 向右移动时，矩形偏左
        r->SetRect(-20, -40, 80, 80);   // 中心偏左20像素
    else if (bsx->dir == LEFT)  // 向左移动时，矩形偏右
        r->SetRect(20, -40, 80, 80);    // 中心偏右20像素
    r->Update();

    // 根据方向移动
    if (bsx->dir == RIGHT)
    {
        bsx->pos.x += bsx->speed;  // 向右移动
    }
    else
    {
        bsx->pos.x -= bsx->speed;  // 向左移动
    }
    r->Update();  // 更新碰撞矩形位置

    // 碰撞检测：与障碍物碰撞
    CBM* bm = CBM::GetBM();
    if (bm->isCollision(r, bsx->dir))  // 如果碰撞到障碍物
    {
        SetNext("star_damage");  // 切换到伤害特效
        m_Ani[m_curA].RePlay();
    }

    // 碰撞检测：与敌人碰撞
    CEM* em = CEM::GetEM();
    if (em->isDetected(r))  // 如果检测到敌人
    {
        SetNext("star_damage");  // 切换到伤害特效
        m_Ani[m_curA].RePlay();
    }

    // 距离限制：如果移动距离超过1000像素，自动销毁
    if (bsx->pos.x - startx > 1000 || bsx->pos.x - startx < -1000)
    {
        SetNext("star_damage");  // 切换到伤害特效
        m_Ani[m_curA].RePlay();
    }
}

void CStar_move::End()  // 结束动作（清理）
{
    // 清理工作（析构函数已处理）
}

void CStar_move::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CStar_move::GetFrame()  // 获取当前动画帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}