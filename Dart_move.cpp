#include "Dart_move.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"
#include "EnemyManager.h"

CDart_move::CDart_move()  // 构造函数
{
    m_Ani = 0;    // 动画数组指针初始化为空
    m_ALen = 0;   // 动画数组长度初始化为0
}

CDart_move::~CDart_move()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CDart_move::Init()  // 初始化移动动作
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

    // 加载飞镖移动动画的 BMP 图像（使用sir kibble的飞镖素材）
    for (int i = 0; i < 4; ++i)
    {
        sprintf_s(str1, 128, "pic\\enemy\\sir kibble\\attack_texiao_0%d.bmp", i);
        sprintf_s(str2, 128, "dart%d", i);
        op->AddBmpAndMirror(str1, str2);  // 加载并生成镜像版本
    }

    // 添加右方向移动图片资源
    op->AddPic("dart0", "dart0", 0, 0, 68, 60, 0x00FF00);
    op->AddPic("dart1", "dart1", 0, 0, 68, 60, 0x00FF00);
    op->AddPic("dart2", "dart2", 0, 0, 68, 60, 0x00FF00);
    op->AddPic("dart3", "dart3", 0, 0, 68, 60, 0x00FF00);

    // 添加左方向移动图片资源（镜像）
    op->AddPic("-dart0", "-dart0", 0, 0, 68, 60, 0x00FF00);
    op->AddPic("-dart1", "-dart1", 0, 0, 68, 60, 0x00FF00);
    op->AddPic("-dart2", "-dart2", 0, 0, 68, 60, 0x00FF00);
    op->AddPic("-dart3", "-dart3", 0, 0, 68, 60, 0x00FF00);

    // 构建向右移动动画序列（4帧循环，旋转效果）
    m_Ani[0].AddFrame("dart0", 0, -30, 3);  // 帧名，x偏移，y偏移，持续时间
    m_Ani[0].AddFrame("dart1", 0, -30, 3);
    m_Ani[0].AddFrame("dart2", 0, -30, 3);
    m_Ani[0].AddFrame("dart3", 0, -30, 3);

    // 构建向左移动动画序列（镜像版）
    m_Ani[1].AddFrame("-dart0", 0, -30, 3);
    m_Ani[1].AddFrame("-dart1", 0, -30, 3);
    m_Ani[1].AddFrame("-dart2", 0, -30, 3);
    m_Ani[1].AddFrame("-dart3", 0, -30, 3);
}

void CDart_move::Run()  // 运行移动逻辑
{
    COutput* op = COutput::GetOP();
    CRect* r = m_tag->GetRect();    // 获取武器碰撞矩形
    BSX* bsx = m_tag->GetSX();      // 获取武器状态

    // 初始化方向（只执行一次）
    if (once)
    {
        // 飞镖方向已在发射时设置，这里直接使用
        if (bsx->dir == RIGHT)  // 如果方向为右
        {
            m_curA = 0;     // 使用向右动画
        }
        else if (bsx->dir == LEFT)  // 如果方向为左
        {
            m_curA = 1;     // 使用向左动画
        }
        once = false;  // 标记已初始化
    }

    m_Ani[m_curA].SetPos(bsx->pos.x, bsx->pos.y);  // 设置动画位置
    m_Ani[m_curA].Run();  // 运行动画

    if (m_Ani[m_curA].GetState() == A_STOP)  // 如果动画停止，重新播放
    {
        m_Ani[m_curA].RePlay();
    }

    // 更新碰撞矩形
    r->SetTag(&bsx->pos.x, &bsx->pos.y);
    r->SetRect(0, -30, 60, 60);   // 设置碰撞范围
    r->Update();

    // 根据方向移动
    if (bsx->dir == RIGHT)
    {
        bsx->pos.x += bsx->speed;  // 向右移动
    }
    else if (bsx->dir == LEFT)
    {
        bsx->pos.x -= bsx->speed;  // 向左移动
    }
    r->Update();  // 更新碰撞矩形位置

    // 碰撞检测：与障碍物碰撞
    CBM* bm = CBM::GetBM();
    if (bm->isCollision(r, bsx->dir))  // 如果碰撞到障碍物
    {
        SetNext("dart_damage");  // 切换到伤害特效
        m_Ani[m_curA].RePlay();
    }

    // 碰撞检测：与玩家碰撞
    CHero* hero = CHero::GetHero();
    CRect* heroRect = hero->GetRect();
    if (heroRect->isDetected(r))  // 如果检测到玩家
    {
        hero->Damage();  // 对玩家造成伤害
        SetNext("dart_damage");  // 切换到伤害特效
        m_Ani[m_curA].RePlay();
    }

    // 距离限制：如果移动距离超过800像素，自动销毁
    if (bsx->pos.x - startx > 800 || bsx->pos.x - startx < -800)
    {
        SetNext("dart_damage");  // 切换到伤害特效
        m_Ani[m_curA].RePlay();
    }
}

void CDart_move::End()  // 结束动作（清理）
{
    // 清理工作（析构函数已处理）
}

void CDart_move::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CDart_move::GetFrame()  // 获取当前动画帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
