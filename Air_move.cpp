#include "Air_move.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"
#include "EnemyManager.h"

// 构造函数
CAir_move::CAir_move()
{
    m_Ani = 0;
    m_ALen = 0;
}

// 析构函数，释放动画资源
CAir_move::~CAir_move()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;
        else
            delete[] m_Ani;
    }
}

// 初始化移动动作
void CAir_move::Init()
{
    BSX* bsx = m_tag->GetSX();
    startx = bsx->pos.x;  // 记录起始X坐标
    once = true;          // 标记是否首次运行
    m_curA = 0;

    if (m_Ani)  // 已初始化则跳过
        return;

    m_ALen = 2;  // 左右两个方向动画
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载飞行动画图片资源
    for (int i = 0; i < 6; ++i)
    {
        sprintf_s(str1, 128, "pic\\kirby\\kirby_fly\\air_0%d.bmp", i);
        sprintf_s(str2, 128, "air%d", i);
        op->AddBmpAndMirror(str1, str2);
    }

    // 添加右向飞行帧
    op->AddPic("air0", "air0", 0, 0, 88, 88, 0x00FF00);
    op->AddPic("air1", "air1", 0, 0, 88, 74, 0x00FF00);
    op->AddPic("air2", "air2", 0, 0, 88, 88, 0x00FF00);
    op->AddPic("air3", "air3", 0, 0, 88, 105, 0x00FF00);
    op->AddPic("air4", "air4", 0, 0, 88, 78, 0x00FF00);
    op->AddPic("air5", "air5", 0, 0, 88, 64, 0x00FF00);

    // 添加左向飞行帧
    op->AddPic("-air0", "-air0", 0, 0, 88, 88, 0x00FF00);
    op->AddPic("-air1", "-air1", 0, 0, 88, 74, 0x00FF00);
    op->AddPic("-air2", "-air2", 0, 0, 88, 88, 0x00FF00);
    op->AddPic("-air3", "-air3", 0, 0, 88, 105, 0x00FF00);
    op->AddPic("-air4", "-air4", 0, 0, 88, 78, 0x00FF00);
    op->AddPic("-air5", "-air5", 0, 0, 88, 64, 0x00FF00);

    // 构建右向飞行动画
    m_Ani[0].AddFrame("air0", 45, -43, 4);
    m_Ani[0].AddFrame("air1", 45, -46, 4);
    m_Ani[0].AddFrame("air2", 45, -43, 4);
    m_Ani[0].AddFrame("air3", 45, -41, 4);
    m_Ani[0].AddFrame("air4", 45, -45, 4);
    m_Ani[0].AddFrame("air5", 45, -49, 4);

    // 构建左向飞行动画
    m_Ani[1].AddFrame("-air0", -45, -43, 4);
    m_Ani[1].AddFrame("-air1", -45, -46, 4);
    m_Ani[1].AddFrame("-air2", -45, -43, 4);
    m_Ani[1].AddFrame("-air3", -45, -41, 4);
    m_Ani[1].AddFrame("-air4", -45, -45, 4);
    m_Ani[1].AddFrame("-air5", -45, -49, 4);
}

// 每帧运行移动动作逻辑
void CAir_move::Run()
{
    CRect* r = m_tag->GetRect();
    BSX* bsx = m_tag->GetSX();

    CHero* hero = CHero::GetHero();
    SX* hsx = hero->GetSX();

    // 首次运行时确定武器方向和动画
    if (once)
    {
        if (hsx->face == RIGHT)
        {
            m_curA = 0;        // 右向动画
            bsx->dir = RIGHT;  // 武器向右
        }
        else if (hsx->face == LEFT)
        {
            m_curA = 1;       // 左向动画
            bsx->dir = LEFT;  // 武器向左
        }
        once = false;  // 标记已初始化方向
    }

    // 运行动画
    m_Ani[m_curA].SetPos(bsx->pos.x, bsx->pos.y);
    m_Ani[m_curA].Run();
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_Ani[m_curA].RePlay();  // 循环播放动画
    }

    // 更新碰撞框
    r->SetTag(&bsx->pos.x, &bsx->pos.y);
    if (bsx->dir == RIGHT)
        r->SetRect(20, -40, 80, 80);   // 右向碰撞框
    else if (bsx->dir == LEFT)
        r->SetRect(-20, -40, 80, 80);  // 左向碰撞框
    r->Update();

    // 根据方向移动武器
    if (bsx->dir == RIGHT)
        bsx->pos.x += bsx->speed;
    else
        bsx->pos.x -= bsx->speed;

    // 检查与障碍物的碰撞
    CBM* bm = CBM::GetBM();
    if (bm->isCollision(r, bsx->dir))
    {
        SetNext("air_damage");  // 切换到受伤害动作
        m_Ani[m_curA].RePlay();
    }

    // 检查与敌人的碰撞
    CEM* em = CEM::GetEM();
    if (em->isDetected(r))
    {
        SetNext("air_damage");
        m_Ani[m_curA].RePlay();
    }

    // 检查移动距离是否超过300像素
    if (bsx->pos.x - startx > 300 || bsx->pos.x - startx < -300)
    {
        SetNext("air_damage");
        m_Ani[m_curA].RePlay();
    }
}

void CAir_move::End()
{
    // 动作结束处理（当前为空）
}

void CAir_move::SetNext(const char* key)
{
    m_tag->SetNextAct(key);  // 切换到下一个动作
}

FRAME* CAir_move::GetFrame()
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}