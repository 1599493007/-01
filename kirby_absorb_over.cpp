#include "kirby_absorb_over.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"

CKirby_absorbover::CKirby_absorbover()
{
    m_Ani = 0;
    m_ALen = 0;
}

CKirby_absorbover::~CKirby_absorbover()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;
        else
            delete[] m_Ani;
    }
}

void CKirby_absorbover::Init()
{
    m_curA = 0;                                 // 当前动画索引
    if (m_Ani) return;                          // 防止重复初始化

    m_ALen = 2;                                 // 两个动画：向右和向左
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载吸收结束动画帧（第10到12帧）
    for (int i = 10; i < 13; ++i)
    {
        sprintf_s(str1, 128, "pic\\kirby\\kirby_absorb\\absorb_0%d.bmp", i);
        sprintf_s(str2, 128, "kirby_absorb%d", i);
        op->AddBmpAndMirror(str1, str2);        // 加载并生成镜像版本
    }

    // 添加右方向图片资源
    op->AddPic("kirby_absorb10", "kirby_absorb10", 0, 0, 84, 68, 0x00FF00);
    op->AddPic("kirby_absorb11", "kirby_absorb11", 0, 0, 92, 64, 0x00FF00);
    op->AddPic("kirby_absorb12", "kirby_absorb12", 0, 0, 80, 68, 0x00FF00);

    // 添加左方向图片资源（镜像）
    op->AddPic("-kirby_absorb10", "-kirby_absorb10", 0, 0, 84, 68, 0x00FF00);
    op->AddPic("-kirby_absorb11", "-kirby_absorb11", 0, 0, 92, 64, 0x00FF00);
    op->AddPic("-kirby_absorb12", "-kirby_absorb12", 0, 0, 80, 68, 0x00FF00);

    // 构建向右吸收结束动画序列
    m_Ani[0].AddFrame("kirby_absorb10", 2, -29, 2);
    m_Ani[0].AddFrame("kirby_absorb11", 6, -24, 2);
    m_Ani[0].AddFrame("kirby_absorb12", 0, -33, 2);

    // 构建向左吸收结束动画序列
    m_Ani[1].AddFrame("-kirby_absorb10", -2, -29, 2);
    m_Ani[1].AddFrame("-kirby_absorb11", -6, -24, 2);
    m_Ani[1].AddFrame("-kirby_absorb12", 0, -33, 2);

    // 重新播放动画，确保初始状态正确
    m_Ani[0].RePlay();
    m_Ani[1].RePlay();
}

void CKirby_absorbover::Run()
{
    CGameInput* gi = CGameInput::GetGI();
    COutput* op = COutput::GetOP();
    SX* sx = m_tag->GetSX();
    CRect* r = m_tag->GetRect();
    CBM* bm = CBM::GetBM();

    // 根据方向或面向选择动画
    if (sx->dir == DIR_RIGHT)
        m_curA = 0;
    else if (sx->dir == DIR_LEFT)
        m_curA = 1;
    else if (sx->face == RIGHT)
        m_curA = 0;
    else if (sx->face == LEFT)
        m_curA = 1;

    m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y);
    m_Ani[m_curA].Run();

    // 如果动画播放完毕，切换回待机状态
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_tag->SetNextAct("kirby_idle");
        m_Ani[m_curA].RePlay();
    }

    // 更新角色碰撞矩形
    r->SetTag(&sx->pos.x, &sx->pos.y);
    r->SetRect(0, -36, 80, 75);
    r->Update();
    // 注意：此处未处理移动、输入、碰撞等，因为是结束过渡动画
}

void CKirby_absorbover::End()
{
    // 清理工作
}

void CKirby_absorbover::SetNext(const char* key)
{
    m_tag->SetNextAct(key);
}

FRAME* CKirby_absorbover::GetFrame()
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}