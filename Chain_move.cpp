#include "Chain_move.h"
#include "GameOutPut.h"
#include "Animation.h"
#include "Weapon.h"
#include "Hero.h"
#include "BarrierManager.h"
#include "Chain_damage.h"

CChain_Move::CChain_Move()  // 构造函数
{
    m_Ani = 0;       // 动画数组指针初始化为空
    m_ALen = 0;      // 动画数组长度初始化为0
    distance = 0.0f; // 飞行距离初始化为0
}

CChain_Move::~CChain_Move()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CChain_Move::Init()  // 初始化锁链移动动作
{
    m_curA = 0;  // 当前动画索引
    if (m_Ani) return;  // 如果已初始化，直接返回

    m_ALen = 2;  // 两个动画：向右和向左飞行
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载锁链飞行动画（使用waddle doo的攻击特效素材，4帧链条效果）
    for (int i = 0; i < 4; ++i)
    {
        sprintf_s(str1, 128, "pic\\enemy\\waddle doo\\attack_texiao_0%d.bmp", i);
        sprintf_s(str2, 128, "chain_move%d", i);
        op->AddBmpAndMirror(str1, str2);
    }

    // 添加右方向锁链图片资源
    op->AddPic("chain_move0", "chain_move0", 0, 0, 96, 64, 0x00FF00);
    op->AddPic("chain_move1", "chain_move1", 0, 0, 96, 64, 0x00FF00);
    op->AddPic("chain_move2", "chain_move2", 0, 0, 96, 64, 0x00FF00);
    op->AddPic("chain_move3", "chain_move3", 0, 0, 96, 64, 0x00FF00);

    // 添加左方向锁链图片资源（镜像）
    op->AddPic("-chain_move0", "-chain_move0", 0, 0, 96, 64, 0x00FF00);
    op->AddPic("-chain_move1", "-chain_move1", 0, 0, 96, 64, 0x00FF00);
    op->AddPic("-chain_move2", "-chain_move2", 0, 0, 96, 64, 0x00FF00);
    op->AddPic("-chain_move3", "-chain_move3", 0, 0, 96, 64, 0x00FF00);

    // 构建向右飞行动画序列（4帧链条循环效果）
    m_Ani[0].AddFrame("chain_move0", 0, -32, 3);  // 链条1
    m_Ani[0].AddFrame("chain_move1", 0, -32, 3);  // 链条2
    m_Ani[0].AddFrame("chain_move2", 0, -32, 3);  // 链条3
    m_Ani[0].AddFrame("chain_move3", 0, -32, 3);  // 链条4

    // 构建向左飞行动画序列（镜像版）
    m_Ani[1].AddFrame("-chain_move0", 0, -32, 3);
    m_Ani[1].AddFrame("-chain_move1", 0, -32, 3);
    m_Ani[1].AddFrame("-chain_move2", 0, -32, 3);
    m_Ani[1].AddFrame("-chain_move3", 0, -32, 3);
}

void CChain_Move::Run()  // 运行锁链移动逻辑
{
    COutput* op = COutput::GetOP();
    BSX* wsx = m_tag->GetSX();    // 获取锁链状态
    CRect* r = m_tag->GetRect();  // 获取锁链碰撞矩形
    CBM* bm = CBM::GetBM();       // 获取障碍物管理器

    // 根据方向选择动画
    if (wsx->dir == RIGHT)
        m_curA = 0;  // 向右飞行
    else if (wsx->dir == LEFT)
        m_curA = 1;  // 向左飞行

    // 设置动画位置并运行
    m_Ani[m_curA].SetPos(wsx->pos.x, wsx->pos.y);
    m_Ani[m_curA].Run();

    // 如果动画停止，重新播放
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_Ani[m_curA].RePlay();
    }

    // 更新碰撞矩形
    r->SetTag(&wsx->pos.x, &wsx->pos.y);
    r->SetRect(0, -32, 80, 64);  // 锁链的碰撞范围
    r->Update();

    // 锁链移动（根据方向）
    if (wsx->dir == RIGHT)
    {
        wsx->pos.x += wsx->speed;
        distance += wsx->speed;
    }
    else if (wsx->dir == LEFT)
    {
        wsx->pos.x -= wsx->speed;
        distance += wsx->speed;
    }

    // 检测是否碰到玩家
    CHero* hero = CHero::GetHero();
    CRect* heroRect = hero->GetRect();
    
    if (heroRect->isDetected(r))
    {
        // 对玩家造成伤害
        hero->Damage();
        
        // 切换到锁链打击效果
        SetNext("chain_damage");
        m_Ani[m_curA].RePlay();
        return;
    }

    // 检测是否碰到障碍物
    if (bm->isCollision(r, wsx->dir))
    {
        // 切换到锁链打击效果
        SetNext("chain_damage");
        m_Ani[m_curA].RePlay();
        return;
    }

    // 检测飞行距离（锁链最大飞行距离600像素）
    if (distance >= 600)
    {
        // 超出距离，锁链消失
        m_tag->Damage();
    }
}

void CChain_Move::End()  // 结束动作
{
    // 清理工作
}

void CChain_Move::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CChain_Move::GetFrame()  // 获取当前帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}

