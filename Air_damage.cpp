#include "Air_damage.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"

// 构造函数
CAir_damage::CAir_damage()
{
    m_Ani = 0;    // 动画指针初始化为空
    m_ALen = 0;   // 动画数组长度初始化为0
}

// 析构函数，释放动画资源
CAir_damage::~CAir_damage()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;        // 单个动画对象
        else
            delete[] m_Ani;      // 动画数组
    }
}

// 初始化受伤害动作
void CAir_damage::Init()
{
    m_curA = 0;       // 当前动画索引
    if (m_Ani)        // 如果已初始化，直接返回
        return;

    m_ALen = 2;       // 两个动画方向（右、左）
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();  // 初始化每个动画对象

    COutput* op = COutput::GetOP();  // 获取输出管理器
    char str1[128];
    char str2[128];

    // 加载爆炸效果图片资源
    for (int i = 2; i < 5; ++i)
    {
        sprintf_s(str1, 128, "pic\\texiao\\air\\airdamage%d.bmp", i);
        sprintf_s(str2, 128, "airdamage%d", i);
        op->AddBmpAndMirror(str1, str2);  // 添加原图和镜像图
    }

    // 添加右向爆炸帧图片
    op->AddPic("airdamage2", "airdamage2", 0, 0, 80, 80, 0x00FF00);
    op->AddPic("airdamage3", "airdamage3", 0, 0, 80, 80, 0x00FF00);
    op->AddPic("airdamage4", "airdamage4", 0, 0, 80, 80, 0x00FF00);

    // 添加左向爆炸帧图片
    op->AddPic("-airdamage2", "-airdamage2", 0, 0, 80, 80, 0x00FF00);
    op->AddPic("-airdamage3", "-airdamage3", 0, 0, 80, 80, 0x00FF00);
    op->AddPic("-airdamage4", "-airdamage4", 0, 0, 80, 80, 0x00FF00);

    // 构建右向爆炸动画序列
    m_Ani[0].AddFrame("airdamage2", 20, -40, 4);
    m_Ani[0].AddFrame("airdamage3", 20, -40, 4);
    m_Ani[0].AddFrame("airdamage4", 20, -40, 4);

    // 构建左向爆炸动画序列
    m_Ani[1].AddFrame("-airdamage2", -20, -40, 4);
    m_Ani[1].AddFrame("-airdamage3", -20, -40, 4);
    m_Ani[1].AddFrame("-airdamage4", -20, -40, 4);

    // 播放动画
    m_Ani[0].RePlay();
    m_Ani[1].RePlay();
}

// 每帧运行受伤害动作逻辑
void CAir_damage::Run()
{
    COutput* op = COutput::GetOP();
    CRect* r = m_tag->GetRect();       // 获取武器碰撞框
    BSX* bsx = m_tag->GetSX();         // 获取武器属性
    CBM* bm = CBM::GetBM();            // 获取障碍管理器

    CHero* hero = CHero::GetHero();    // 获取英雄对象
    SX* hsx = hero->GetSX();           // 获取英雄属性

    // 根据武器方向选择动画
    if (bsx->dir == RIGHT)
        m_curA = 0;  // 右向动画
    else
        m_curA = 1;  // 左向动画

    // 设置动画位置并运行
    m_Ani[m_curA].SetPos(bsx->pos.x, bsx->pos.y);
    m_Ani[m_curA].Run();

    // 如果动画播放完毕，触发武器伤害
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_tag->Damage();  // 调用武器的Damage方法
    }

    // 更新碰撞框位置
    r->SetTag(&bsx->pos.x, &bsx->pos.y);
    if (bsx->dir == RIGHT)
        r->SetRect(0, -40, 1, 1);
    else if (bsx->dir == LEFT)
        r->SetRect(0, -40, 1, 1);
    r->Update();  // 更新碰撞框坐标
}

void CAir_damage::End()
{
    // 动作结束处理（当前为空）
}

// 设置下一个动作
void CAir_damage::SetNext(const char* key)
{
    m_tag->SetNextAct(key);  // 调用武器的切换动作方法
}

// 获取当前动画帧信息
FRAME* CAir_damage::GetFrame()
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}