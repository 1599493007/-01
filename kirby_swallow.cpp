#include "kirby_swallow.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"

CKirby_swallow::CKirby_swallow()
{
    m_Ani = 0;                               // 动画数组指针初始化为空
    m_ALen = 0;                              // 动画数组长度初始化为0
}

CKirby_swallow::~CKirby_swallow()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;                     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;                   // 否则删除整个动画数组
    }
}

void CKirby_swallow::Init()
{
    m_curA = 0;                               // 当前动画索引（0向右，1向左）
    if (m_Ani) return;                        // 如果已初始化，直接返回

    m_ALen = 2;                               // 动画数组长度：向右和向左吞咽动画
    m_Ani = new CAni[m_ALen];                 // 动态分配动画数组
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();                      // 初始化每个动画对象

    COutput* op = COutput::GetOP();           // 获取输出管理器单例
    char str1[128];
    char str2[128];

    // 加载吞咽动作的 BMP 图像（共6帧），并生成正反两个版本
    for (int i = 0; i < 6; ++i)
    {
        sprintf_s(str1, 128, "pic\\kirby_big\\kirby_swallow\\swallow_0%d.bmp", i);
        sprintf_s(str2, 128, "swallow%d", i);
        op->AddBmpAndMirror(str1, str2);      // 加载并镜像（用于向左动画）
    }

    // 为每个吞咽帧添加图片资源（右方向）
    op->AddPic("swallow0", "swallow0", 0, 0, 120, 56, 0x00FF00);
    op->AddPic("swallow1", "swallow1", 0, 0, 128, 44, 0x00FF00);
    op->AddPic("swallow2", "swallow2", 0, 0, 104, 56, 0x00FF00);
    op->AddPic("swallow3", "swallow3", 0, 0, 72, 88, 0x00FF00);
    op->AddPic("swallow4", "swallow4", 0, 0, 88, 68, 0x00FF00);
    op->AddPic("swallow5", "swallow5", 0, 0, 88, 72, 0x00FF00);

    // 为每个吞咽帧添加图片资源（左方向，镜像版本）
    op->AddPic("-swallow0", "-swallow0", 0, 0, 120, 56, 0x00FF00);
    op->AddPic("-swallow1", "-swallow1", 0, 0, 128, 44, 0x00FF00);
    op->AddPic("-swallow2", "-swallow2", 0, 0, 104, 56, 0x00FF00);
    op->AddPic("-swallow3", "-swallow3", 0, 0, 72, 88, 0x00FF00);
    op->AddPic("-swallow4", "-swallow4", 0, 0, 88, 68, 0x00FF00);
    op->AddPic("-swallow5", "-swallow5", 0, 0, 88, 72, 0x00FF00);

    // 构建向右吞咽动画序列（6帧）
    m_Ani[0].AddFrame("swallow0", 0, -27, 4); // 帧名，x偏移，y偏移，持续时间
    m_Ani[0].AddFrame("swallow1", 0, -21, 4);
    m_Ani[0].AddFrame("swallow2", 0, -27, 4);
    m_Ani[0].AddFrame("swallow3", 0, -43, 4);
    m_Ani[0].AddFrame("swallow4", 0, -33, 4);
    m_Ani[0].AddFrame("swallow5", 0, -35, 4);

    // 构建向左吞咽动画序列（镜像版）
    m_Ani[1].AddFrame("-swallow0", 0, -27, 4);
    m_Ani[1].AddFrame("-swallow1", 0, -21, 4);
    m_Ani[1].AddFrame("-swallow2", 0, -27, 4);
    m_Ani[1].AddFrame("-swallow3", 0, -43, 4);
    m_Ani[1].AddFrame("-swallow4", 0, -33, 4);
    m_Ani[1].AddFrame("-swallow5", 0, -35, 4);

    // 重新播放动画，确保初始状态正确
    m_Ani[0].RePlay();
    m_Ani[1].RePlay();
}

void CKirby_swallow::Run()
{
    CGameInput* gi = CGameInput::GetGI();     // 获取输入管理器
    COutput* op = COutput::GetOP();           // 获取输出管理器
    SX* sx = m_tag->GetSX();                  // 获取角色状态
    CRect* r = m_tag->GetRect();              // 获取角色碰撞矩形
    CBM* bm = CBM::GetBM();                   // 获取障碍物管理器

    // 根据角色方向或面向决定当前动画索引
    if (sx->dir == DIR_RIGHT)
        m_curA = 0;
    else if (sx->dir == DIR_LEFT)
        m_curA = 1;
    else if (sx->face == RIGHT)
        m_curA = 0;
    else if (sx->face == LEFT)
        m_curA = 1;

    m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y); // 设置动画位置
    m_Ani[m_curA].Run();                        // 运行动画

    // 如果动画播放完毕，切换回待机状态
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_tag->SetNextAct("kirby_idle");        // 切换到普通待机状态
        m_Ani[m_curA].RePlay();                 // 重新播放动画
    }

    // 更新角色碰撞矩形（普通形态尺寸）
    r->SetTag(&sx->pos.x, &sx->pos.y);
    r->SetRect(0, -36, 80, 75);                // 普通形态碰撞矩形
    r->Update();

    // 水平碰撞检测
    r->Update();
    if (bm->isCollision(r, sx->dir))           // 如果碰撞到移动方向的障碍物
    {
        sx->curSpeed.x = 0;                     // 水平速度清零
        sx->dir = 5;                            // 方向设为无意义值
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
        m_Ani[m_curA].RePlay();                 // 重新播放动画
    }
}

void CKirby_swallow::End()
{
    // 清理工作（此处为空，可能由析构函数处理）
}

void CKirby_swallow::SetNext(const char* key)
{
    m_tag->SetNextAct(key);                     // 设置下一个动作
}

FRAME* CKirby_swallow::GetFrame()
{
    // 获取当前动画帧的详细信息
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}