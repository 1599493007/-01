#include "Enemy3_damageB.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy3.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"

// 构造函数
CEnemy3_DamageB::CEnemy3_DamageB()
{
    m_Ani = 0;
    m_ALen = 0;
}

// 析构函数
CEnemy3_DamageB::~CEnemy3_DamageB()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;
        else
            delete[] m_Ani;
    }
}

// 初始化伤害B动作（被武器击中伤害）
void CEnemy3_DamageB::Init()
{
    m_curA = 0;
    
    if (m_Ani)
        return;
    
    m_ALen = 2;  // 两个方向动画
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();
    
    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];
    
    // 加载伤害动画图片（两帧动画）
    for (int i = 0; i < 2; ++i)
    {
        sprintf_s(str1, 128, "pic\\enemy\\waddle doo\\damage_0%d.bmp", i);
        sprintf_s(str2, 128, "enemy3_damage%d", i);
        op->AddBmpAndMirror(str1, str2);
    }
    
    // 添加右向伤害帧
    op->AddPic("enemy3_damage0", "enemy3_damage0", 0, 0, 84, 80, 0x00FF00);
    op->AddPic("enemy3_damage1", "enemy3_damage1", 0, 0, 84, 80, 0x00FF00);
    
    // 添加左向伤害帧
    op->AddPic("-enemy3_damage0", "-enemy3_damage0", 0, 0, 84, 80, 0x00FF00);
    op->AddPic("-enemy3_damage1", "-enemy3_damage1", 0, 0, 84, 80, 0x00FF00);
    
    // 构建右向伤害动画（两帧循环）
    m_Ani[0].AddFrame("enemy3_damage0", -1, -35, 4);
    m_Ani[0].AddFrame("enemy3_damage1", -1, -35, 4);
    
    // 构建左向伤害动画（两帧循环）
    m_Ani[1].AddFrame("-enemy3_damage0", 1, -35, 4);
    m_Ani[1].AddFrame("-enemy3_damage1", 1, -35, 4);
    
    m_Ani[0].RePlay();
    m_Ani[1].RePlay();
}

// 运行动作逻辑（伤害B：被武器击中后的击飞效果）
void CEnemy3_DamageB::Run()
{
    COutput* op = COutput::GetOP();
    ESX* esx = m_tag->GetSX();
    CRect* r = m_tag->GetRect();
    CBM* bm = CBM::GetBM();
    CHero* hero = CHero::GetHero();
    SX* hsx = hero->GetSX();
    
    // 根据方向选择动画
    if (esx->dir == DIR_RIGHT)
        m_curA = 0;
    else if (esx->dir == DIR_LEFT)
        m_curA = 1;
    else if (esx->face == RIGHT)
        m_curA = 0;
    else if (esx->face == LEFT)
        m_curA = 1;
    
    // 设置动画位置并运行
    m_Ani[m_curA].SetPos(esx->pos.x, esx->pos.y);
    m_Ani[m_curA].Run();
    
    // 动画播放完毕后处理状态切换
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        // 如果生命值耗尽且位置低于2000，触发死亡
        if (esx->hp <= 0 && esx->pos.y > 2000)
        {
            m_tag->Damage();  // 调用敌人伤害方法
        }
        // 如果还有生命值，切换回移动状态
        else if (esx->hp > 0)
        {
            m_tag->SetNextAct("enemy3_move");
        }
        m_Ani[m_curA].RePlay();  // 重新播放动画
    }
    
    // 垂直速度处理（向上弹起效果）
    esx->curSpeed.y -= 50 * CKJ::GetKJ()->GetDeltaTime();  // 减速
    if (esx->curSpeed.y <= -esx->maxSpeed.y)  // 限制最大向上速度
    {
        esx->curSpeed.y = -esx->maxSpeed.y;
    }
    esx->pos.y -= esx->curSpeed.y;  // 更新Y轴位置（向上移动）
    
    // 水平移动（根据英雄面向方向）
    if (hsx->face == RIGHT)  // 如果英雄面向右，敌人向右移动
        esx->pos.x += esx->maxSpeed.x;
    else                     // 如果英雄面向左，敌人向左移动
        esx->pos.x -= esx->maxSpeed.x;
    
    r->Update();  // 更新碰撞矩形
}

void CEnemy3_DamageB::End()
{
    // 动作结束处理（空）
}

// 设置下一个动作
void CEnemy3_DamageB::SetNext(const char* key)
{
    m_tag->SetNextAct(key);
}

// 获取当前帧信息
FRAME* CEnemy3_DamageB::GetFrame()
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}