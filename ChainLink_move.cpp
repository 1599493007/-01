#include "ChainLink_move.h"
#include "GameOutPut.h"
#include "Animation.h"
#include "Weapon.h"
#include "Hero.h"
#include "BarrierManager.h"
#include "ChainLink_damage.h"

CChainLink_Move::CChainLink_Move()  // 构造函数
{
    m_Ani = 0;       // 动画数组指针初始化为空
    m_ALen = 0;      // 动画数组长度初始化为0
    m_curA = 0;      // 当前动画索引
    m_distance = 0;   // 飞行距离计数器
    m_startX = 0;    // 起始X位置
}

CChainLink_Move::~CChainLink_Move()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CChainLink_Move::Init()  // 初始化链节移动动作
{
    m_curA = 0;  // 当前动画索引
    if (m_Ani) return;  // 如果已初始化，直接返回

    m_ALen = 2;  // 两个动画：向右和向左
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载4个链节素材，制作360度旋转效果（与飞镖方式一致）
    for (int i = 0; i < 4; ++i)
    {
        sprintf_s(str1, 128, "pic\\enemy\\waddle doo\\attack_texiao_0%d.bmp", i);
        sprintf_s(str2, 128, "chainlink_move%d", i);
        op->AddBmpAndMirror(str1, str2);  // 与飞镖方式一致
    }

    // 构建右方向旋转动画序列（360度旋转）
    for (int i = 0; i < 4; ++i)
    {
        sprintf_s(str1, 128, "chainlink_move%d", i);
        m_Ani[0].AddFrame(str1, 0, -32, 4);  // 每帧4个时间单位
    }

    // 构建左方向旋转动画序列（镜像360度旋转）
    for (int i = 0; i < 4; ++i)
    {
        sprintf_s(str1, 128, "-chainlink_move%d", i);
        m_Ani[1].AddFrame(str1, 0, -32, 4);
    }

    // 记录起始位置
    BSX* wsx = m_tag->GetSX();
    m_startX = wsx->pos.x;
}

void CChainLink_Move::Run()  // 运行链节移动逻辑
{
    COutput* op = COutput::GetOP();
    BSX* wsx = m_tag->GetSX();    // 获取链节状态
    CRect* r = m_tag->GetRect();  // 获取链节碰撞矩形
    CBM* bm = CBM::GetBM();       // 获取障碍物管理器

    // 根据方向选择动画
    if (wsx->dir == RIGHT)
        m_curA = 0;  // 向右
    else if (wsx->dir == LEFT)
        m_curA = 1;  // 向左

    // 设置动画位置并运行
    m_Ani[m_curA].SetPos(wsx->pos.x, wsx->pos.y);
    m_Ani[m_curA].Run();

    // 如果动画停止，重新播放（确保持续显示）
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_Ani[m_curA].RePlay();
    }

    // 更新碰撞矩形
    r->SetTag(&wsx->pos.x, &wsx->pos.y);
    r->SetRect(0, -32, 80, 64);  // 链节的碰撞范围
    r->Update();

    // 链节移动
    if (wsx->dir == RIGHT)
    {
        wsx->pos.x += wsx->speed;
        m_distance += wsx->speed;
    }
    else if (wsx->dir == LEFT)
    {
        wsx->pos.x -= wsx->speed;
        m_distance += wsx->speed;
    }

    // 检测是否碰到玩家
    CHero* hero = CHero::GetHero();
    CRect* heroRect = hero->GetRect();
    
    if (heroRect->isDetected(r))
    {
        // 对玩家造成伤害
        hero->Damage();
        
        // 切换到链节打击效果
        SetNext("chainlink_damage");
        m_Ani[m_curA].RePlay();
        return;
    }

    // 检测是否碰到障碍物
    if (bm->isCollision(r, wsx->dir))
    {
        // 切换到链节打击效果
        SetNext("chainlink_damage");
        m_Ani[m_curA].RePlay();
        return;
    }

    // 检测飞行距离（最大200像素）
    if (m_distance >= 200)
    {
        char msg[256];
        sprintf_s(msg, "【调试】链节超出距离限制，自动销毁\n");
        OutputDebugStringA(msg);
        m_tag->Damage();
    }
}

void CChainLink_Move::End()  // 结束动作
{
    // 清理工作
}

void CChainLink_Move::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CChainLink_Move::GetFrame()  // 获取当前帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}