#include "kirby_spit.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"

CKirby_spit::CKirby_spit()
{
    m_Ani = 0;                               // 动画数组指针初始化为空
    m_ALen = 0;                              // 动画数组长度初始化为0
}

CKirby_spit::~CKirby_spit()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;                     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;                   // 否则删除整个动画数组
    }
}

void CKirby_spit::Init()
{
    m_curA = 0;                               // 当前动画索引（0向右，1向左）
    if (m_Ani) return;                        // 如果已初始化，直接返回

    m_ALen = 2;                               // 动画数组长度：向右和向左吐息动画
    m_Ani = new CAni[m_ALen];                 // 动态分配动画数组
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();                      // 初始化每个动画对象

    COutput* op = COutput::GetOP();           // 获取输出管理器单例
    char str1[128];
    char str2[128];

    // 加载吐息动作的 BMP 图像（共6帧），并生成正反两个版本
    for (int i = 0; i < 6; ++i)
    {
        sprintf_s(str1, 128, "pic\\kirby_big\\kirby_spit\\spit_0%d.bmp", i);
        sprintf_s(str2, 128, "spit%d", i);
        op->AddBmpAndMirror(str1, str2);      // 加载并镜像（用于向左动画）
    }

    // 为每个吐息帧添加图片资源（右方向）
    op->AddPic("spit0", "spit0", 0, 0, 200, 88, 0x00FF00);
    op->AddPic("spit1", "spit1", 0, 0, 240, 88, 0x00FF00);
    op->AddPic("spit2", "spit2", 0, 0, 268, 84, 0x00FF00);
    op->AddPic("spit3", "spit3", 0, 0, 84, 84, 0x00FF00);
    op->AddPic("spit4", "spit4", 0, 0, 88, 80, 0x00FF00);
    op->AddPic("spit5", "spit5", 0, 0, 84, 76, 0x00FF00);

    // 为每个吐息帧添加图片资源（左方向，镜像版本）
    op->AddPic("-spit0", "-spit0", 0, 0, 200, 88, 0x00FF00);
    op->AddPic("-spit1", "-spit1", 0, 0, 240, 88, 0x00FF00);
    op->AddPic("-spit2", "-spit2", 0, 0, 268, 84, 0x00FF00);
    op->AddPic("-spit3", "-spit3", 0, 0, 84, 84, 0x00FF00);
    op->AddPic("-spit4", "-spit4", 0, 0, 88, 80, 0x00FF00);
    op->AddPic("-spit5", "-spit5", 0, 0, 84, 76, 0x00FF00);

    // 构建向右吐息动画序列（6帧）
    m_Ani[0].AddFrame("spit0", -2, -43, 2);   // 帧名，x偏移，y偏移，持续时间
    m_Ani[0].AddFrame("spit1", 2, -43, 2);
    m_Ani[0].AddFrame("spit2", 0, -41, 2);
    m_Ani[0].AddFrame("spit3", 0, -41, 2);
    m_Ani[0].AddFrame("spit4", -2, -39, 2);
    m_Ani[0].AddFrame("spit5", -4, -37, 2);

    // 构建向左吐息动画序列（镜像版）
    m_Ani[1].AddFrame("-spit0", 2, -43, 2);
    m_Ani[1].AddFrame("-spit1", -2, -43, 2);
    m_Ani[1].AddFrame("-spit2", 0, -41, 2);
    m_Ani[1].AddFrame("-spit3", 0, -41, 2);
    m_Ani[1].AddFrame("-spit4", 2, -39, 2);
    m_Ani[1].AddFrame("-spit5", 4, -37, 2);

    // 重新播放动画，确保初始状态正确
    m_Ani[0].RePlay();
    m_Ani[1].RePlay();
}

void CKirby_spit::Run()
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

    // 垂直速度模拟（重力加速度）
    sx->curSpeed.y += sx->g * CKJ::GetKJ()->GetDeltaTime(); // 重力加速度
    if (sx->curSpeed.y >= sx->maxSpeed.y)       // 限制最大下落速度
        sx->curSpeed.y = sx->maxSpeed.y;
    sx->pos.y += sx->curSpeed.y;                // 更新垂直位置

    // 垂直碰撞检测
    r->Update();
    if (bm->isCollision(r, DIR_DOWN))           // 如果碰撞到地面
    {
        sx->state = DIR_IDLE;                   // 状态设为待机
    }
    else                                        // 如果悬空
    {
        sx->state = DIR_DOWN;                   // 状态设为下落
    }
}

void CKirby_spit::End()
{
    // 清理工作（此处为空，可能由析构函数处理）
}

void CKirby_spit::SetNext(const char* key)
{
    m_tag->SetNextAct(key);                     // 设置下一个动作
}

FRAME* CKirby_spit::GetFrame()
{
    // 获取当前动画帧的详细信息
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}