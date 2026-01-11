#include "Enemy2_damageA.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy2.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"

// 构造函数
CEnemy2_DamageA::CEnemy2_DamageA()
{
    m_Ani = 0;   // 动画指针初始化为空
    m_ALen = 0;  // 动画数组长度初始化为0
}

// 析构函数
CEnemy2_DamageA::~CEnemy2_DamageA()
{
    if (m_Ani)   // 如果动画存在
    {
        if (m_ALen == 1)
            delete m_Ani;     // 删除单个动画
        else
            delete[] m_Ani;   // 删除动画数组
    }
}

// 初始化伤害A动作（近距离接触伤害）
void CEnemy2_DamageA::Init()
{
    m_curA = 0;  // 当前动画索引设为0

    if (m_Ani)   // 如果已初始化，直接返回
        return;

    m_ALen = 2;  // 两个动画（左右两个方向）
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();

    // 加载并镜像伤害动画图片（使用sir kibble的图片资源）
    op->AddBmpAndMirror("pic\\enemy\\sir kibble\\damage_02.bmp", "enemy2_damage2");

    // 添加右向伤害图片
    op->AddPic("enemy2_damage2", "enemy2_damage2", 0, 0, 96, 80, 0x00FF00);
    // 添加左向伤害图片
    op->AddPic("-enemy2_damage2", "-enemy2_damage2", 0, 0, 96, 80, 0x00FF00);

    // 构建右向伤害动画
    m_Ani[0].AddFrame("enemy2_damage2", -9, -45, 4);
    // 构建左向伤害动画
    m_Ani[1].AddFrame("-enemy2_damage2", 9, -45, 4);
}

// 运行动作逻辑（伤害A：近距离接触伤害）
void CEnemy2_DamageA::Run()
{
    COutput* op = COutput::GetOP();
    ESX* esx = m_tag->GetSX();      // 获取敌人属性
    CRect* r = m_tag->GetRect();    // 获取碰撞矩形
    CBM* bm = CBM::GetBM();         // 获取障碍管理器

    // 根据敌人方向选择动画
    if (esx->dir == DIR_RIGHT)
        m_curA = 0;  // 右向动画
    else if (esx->dir == DIR_LEFT)
        m_curA = 1;  // 左向动画
    else if (esx->face == RIGHT)    // 根据面向选择
        m_curA = 0;
    else if (esx->face == LEFT)
        m_curA = 1;

    // 设置动画位置并运行
    m_Ani[m_curA].SetPos(esx->pos.x, esx->pos.y);
    m_Ani[m_curA].Run();

    // 如果动画播放完毕，重新播放（循环播放）
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_Ani[m_curA].RePlay();
    }

    // 获取英雄信息
    CHero* hero = CHero::GetHero();
    SX* hsx = hero->GetSX();

    // 计算敌人与英雄的距离
    // 如果距离大于70像素，向英雄方向移动
    // 注意：这里的阈值是70，而Enemy1是50，说明Enemy2有更远的攻击/接触范围
    if (esx->pos.x - hsx->pos.x > 70 || esx->pos.x - hsx->pos.x < -70)
    {
        Vector2 dir;
        dir = hsx->pos;            // 英雄位置
        dir -= esx->pos;           // 方向向量 = 英雄位置 - 敌人位置
        dir = dir.Normalize();     // 归一化
        dir = dir * 15;            // 乘以速度系数
        esx->pos += dir;           // 更新敌人位置
    }
    else  // 如果距离小于等于70像素，触发伤害
    {
        m_tag->Damage();  // 调用敌人的Damage方法
    }
}

void CEnemy2_DamageA::End()
{
    // 动作结束处理（空）
}

// 设置下一个动作（伤害A动作没有下一个动作）
void CEnemy2_DamageA::SetNext(const char* key)
{
}

// 获取当前帧信息（伤害A动作不返回帧信息）
FRAME* CEnemy2_DamageA::GetFrame()
{
    return nullptr;
}