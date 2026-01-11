#include "Chain_damage.h"
#include "GameOutPut.h"
#include "Animation.h"
#include "Weapon.h"

CChain_Damage::CChain_Damage()  // 构造函数
{
    m_Ani = 0;    // 动画数组指针初始化为空
    m_ALen = 0;   // 动画数组长度初始化为0
}

CChain_Damage::~CChain_Damage()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CChain_Damage::Init()  // 初始化锁链打击效果
{
    m_curA = 0;  // 当前动画索引
    if (m_Ani) return;  // 如果已初始化，直接返回

    m_ALen = 1;  // 只有一个动画（打击特效）
    m_Ani = new CAni[m_ALen];
    m_Ani[0].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载打击特效动画（使用星星消失特效）
    for (int i = 0; i < 4; ++i)
    {
        sprintf_s(str1, 128, "pic\\texiao\\star\\stardamage%d.bmp", i);
        sprintf_s(str2, 128, "chain_damage%d", i);
        op->AddBmpAndMirror(str1, str2);
    }

    // 添加打击特效图片资源
    op->AddPic("chain_damage0", "chain_damage0", 0, 0, 64, 64, 0x00FF00);
    op->AddPic("chain_damage1", "chain_damage1", 0, 0, 64, 64, 0x00FF00);
    op->AddPic("chain_damage2", "chain_damage2", 0, 0, 64, 64, 0x00FF00);
    op->AddPic("chain_damage3", "chain_damage3", 0, 0, 64, 64, 0x00FF00);

    // 构建打击特效动画序列
    m_Ani[0].AddFrame("chain_damage0", 0, -32, 3);
    m_Ani[0].AddFrame("chain_damage1", 0, -32, 3);
    m_Ani[0].AddFrame("chain_damage2", 0, -32, 3);
    m_Ani[0].AddFrame("chain_damage3", 0, -32, 3);
}

void CChain_Damage::Run()  // 运行锁链打击效果逻辑
{
    COutput* op = COutput::GetOP();
    BSX* wsx = m_tag->GetSX();  // 获取锁链状态

    // 设置动画位置并运行
    m_Ani[m_curA].SetPos(wsx->pos.x, wsx->pos.y);
    m_Ani[m_curA].Run();

    // 如果动画播放完毕，锁链消失
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_tag->Damage();  // 销毁锁链
    }
}

void CChain_Damage::End()  // 结束动作
{
    // 清理工作
}

void CChain_Damage::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CChain_Damage::GetFrame()  // 获取当前帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
