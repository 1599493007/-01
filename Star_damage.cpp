#include "Star_damage.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy1.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Weapon.h"

CStar_damage::CStar_damage()  // 构造函数
{
    m_Ani = 0;   // 动画数组指针初始化为空
    m_ALen = 0;  // 动画数组长度初始化为0
}

CStar_damage::~CStar_damage()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CStar_damage::Init()  // 初始化伤害特效
{
    m_curA = 0;  // 当前动画索引
    if (m_Ani) return;  // 如果已初始化，直接返回

    m_ALen = 2;  // 两个动画：向右和向左的爆炸特效
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();  // 初始化每个动画对象

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载星星伤害特效的 BMP 图像（共4帧）
    for (int i = 0; i < 4; ++i)
    {
        sprintf_s(str1, 128, "pic\\texiao\\star\\stardamage%d.bmp", i);
        sprintf_s(str2, 128, "stardamage%d", i);
        op->AddBmpAndMirror(str1, str2);  // 加载并生成镜像版本
    }

    // 添加右方向特效图片资源
    op->AddPic("stardamage0", "stardamage0", 0, 0, 100, 100, 0x00FF00);
    op->AddPic("stardamage1", "stardamage1", 0, 0, 100, 100, 0x00FF00);
    op->AddPic("stardamage2", "stardamage2", 0, 0, 100, 100, 0x00FF00);
    op->AddPic("stardamage3", "stardamage3", 0, 0, 100, 100, 0x00FF00);

    // 添加左方向特效图片资源（镜像）
    op->AddPic("-stardamage0", "-stardamage0", 0, 0, 100, 100, 0x00FF00);
    op->AddPic("-stardamage1", "-stardamage1", 0, 0, 100, 100, 0x00FF00);
    op->AddPic("-stardamage2", "-stardamage2", 0, 0, 100, 100, 0x00FF00);
    op->AddPic("-stardamage3", "-stardamage3", 0, 0, 100, 100, 0x00FF00);

    // 构建向右爆炸特效动画序列（4帧）
    m_Ani[0].AddFrame("stardamage0", -20, -40, 4);  // 帧名，x偏移，y偏移，持续时间
    m_Ani[0].AddFrame("stardamage1", -20, -40, 4);
    m_Ani[0].AddFrame("stardamage2", -20, -40, 4);
    m_Ani[0].AddFrame("stardamage3", -20, -40, 4);

    // 构建向左爆炸特效动画序列（镜像版）
    m_Ani[1].AddFrame("-stardamage0", 20, -40, 4);
    m_Ani[1].AddFrame("-stardamage1", 20, -40, 4);
    m_Ani[1].AddFrame("-stardamage2", 20, -40, 4);
    m_Ani[1].AddFrame("-stardamage3", 20, -40, 4);

    // 重新播放动画，确保初始状态正确
    m_Ani[0].RePlay();
    m_Ani[1].RePlay();
}

void CStar_damage::Run()  // 运行伤害特效逻辑
{
    COutput* op = COutput::GetOP();
    CRect* r = m_tag->GetRect();    // 获取武器碰撞矩形
    BSX* bsx = m_tag->GetSX();      // 获取武器状态
    CBM* bm = CBM::GetBM();         // 获取障碍物管理器（可能未使用）

    CHero* hero = CHero::GetHero(); // 获取英雄（可能用于方向判断）
    SX* hsx = hero->GetSX();

    // 根据武器方向选择动画
    if (bsx->dir == RIGHT)
        m_curA = 0;  // 向右爆炸
    else
        m_curA = 1;  // 向左爆炸

    m_Ani[m_curA].SetPos(bsx->pos.x, bsx->pos.y);  // 设置动画位置
    m_Ani[m_curA].Run();  // 运行动画

    // 如果动画播放完毕，销毁武器
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_tag->Damage();  // 调用武器的Damage方法（实际是销毁）
    }
}

void CStar_damage::End()  // 结束动作（清理）
{
    // 清理工作（析构函数已处理）
}

void CStar_damage::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CStar_damage::GetFrame()  // 获取当前动画帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}