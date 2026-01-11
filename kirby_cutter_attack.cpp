#include "kirby_cutter_attack.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Hero.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Dart.h"
#include "HWManager.h"

CKirby_cutter_attack::CKirby_cutter_attack()  // 构造函数
{
    m_Ani = 0;    // 动画数组指针初始化为空
    m_ALen = 0;   // 动画数组长度初始化为0
    hasAttacked = false;  // 标记未攻击
}

CKirby_cutter_attack::~CKirby_cutter_attack()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CKirby_cutter_attack::Init()  // 初始化攻击动作
{
    m_curA = 0;  // 当前动画索引
    if (m_Ani) return;  // 如果已初始化，直接返回

    m_ALen = 2;  // 两个动画：向右和向左攻击
    m_Ani = new CAni[m_ALen];
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();

    COutput* op = COutput::GetOP();
    char str1[128];
    char str2[128];

    // 加载卡比飞镖攻击动画（使用kirby_cutter的攻击素材）
    for (int i = 0; i < 6; ++i)
    {
        sprintf_s(str1, 128, "pic\\kirby_cutter\\kirby_attack\\attack_0%d.bmp", i);
        sprintf_s(str2, 128, "kirby_cutter_attack%d", i);
        op->AddBmpAndMirror(str1, str2);
    }

    // 添加右方向攻击图片资源
    op->AddPic("kirby_cutter_attack0", "kirby_cutter_attack0", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("kirby_cutter_attack1", "kirby_cutter_attack1", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("kirby_cutter_attack2", "kirby_cutter_attack2", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("kirby_cutter_attack3", "kirby_cutter_attack3", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("kirby_cutter_attack4", "kirby_cutter_attack4", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("kirby_cutter_attack5", "kirby_cutter_attack5", 0, 0, 96, 72, 0x00FF00);

    // 添加左方向攻击图片资源（镜像）
    op->AddPic("-kirby_cutter_attack0", "-kirby_cutter_attack0", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("-kirby_cutter_attack1", "-kirby_cutter_attack1", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("-kirby_cutter_attack2", "-kirby_cutter_attack2", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("-kirby_cutter_attack3", "-kirby_cutter_attack3", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("-kirby_cutter_attack4", "-kirby_cutter_attack4", 0, 0, 96, 72, 0x00FF00);
    op->AddPic("-kirby_cutter_attack5", "-kirby_cutter_attack5", 0, 0, 96, 72, 0x00FF00);

    // 构建向右攻击动画序列
    m_Ani[0].AddFrame("kirby_cutter_attack0", 0, -35, 4);  // 准备
    m_Ani[0].AddFrame("kirby_cutter_attack1", 0, -35, 3);  // 投掷
    m_Ani[0].AddFrame("kirby_cutter_attack2", 0, -35, 3);
    m_Ani[0].AddFrame("kirby_cutter_attack3", 0, -35, 3);
    m_Ani[0].AddFrame("kirby_cutter_attack4", 0, -35, 3);
    m_Ani[0].AddFrame("kirby_cutter_attack5", 0, -35, 4);  // 收回

    // 构建向左攻击动画序列（镜像版）
    m_Ani[1].AddFrame("-kirby_cutter_attack0", 0, -35, 4);
    m_Ani[1].AddFrame("-kirby_cutter_attack1", 0, -35, 3);
    m_Ani[1].AddFrame("-kirby_cutter_attack2", 0, -35, 3);
    m_Ani[1].AddFrame("-kirby_cutter_attack3", 0, -35, 3);
    m_Ani[1].AddFrame("-kirby_cutter_attack4", 0, -35, 3);
    m_Ani[1].AddFrame("-kirby_cutter_attack5", 0, -35, 4);
}

void CKirby_cutter_attack::Run()  // 运行攻击逻辑
{
    COutput* op = COutput::GetOP();
    SX* sx = m_tag->GetSX();      // 获取卡比状态
    CRect* r = m_tag->GetRect();  // 获取卡比碰撞矩形
    CBM* bm = CBM::GetBM();       // 获取障碍物管理器

    // 根据面向方向选择动画
    if (sx->face == RIGHT)
        m_curA = 0;  // 向右攻击
    else if (sx->face == LEFT)
        m_curA = 1;  // 向左攻击

    m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y);  // 设置动画位置
    m_Ani[m_curA].Run();  // 运行动画

    // 更新碰撞矩形
    r->SetTag(&sx->pos.x, &sx->pos.y);
    r->SetRect(0, -36, 80, 75);
    r->Update();

    // 在第2帧（投掷帧）发射飞镖
    if (m_Ani[m_curA].GetCurFrameI() == 1 && !hasAttacked)
    {
        // 创建飞镖武器
        CDart* dart = new CDart;
        BSX* dsx = dart->GetSX();
        
        // 设置飞镖初始位置（在卡比前方）
        dsx->pos.x = sx->pos.x;
        dsx->pos.y = sx->pos.y - 20;  // 稍微偏上
        
        // 设置飞镖方向
        dsx->dir = sx->face;
        
        // 初始化飞镖
        dart->Init();
        
        // 添加到玩家武器管理器
        CHWManager* hwm = CHWManager::GetHWManager();
        hwm->AddWeapon(dart);
        
        hasAttacked = true;  // 标记已攻击
    }

    // 如果动画播放完毕，返回待机状态
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        hasAttacked = false;  // 重置攻击标记
        SetNext("kirby_idle");  // 切换回待机状态
        m_Ani[m_curA].RePlay();
    }

    // 重力模拟
    sx->pos.y += 1;
    r->Update();
    if (bm->isCollision(r, DIR_DOWN))
    {
        sx->state = DIR_IDLE;
    }
    else
    {
        sx->state = DIR_DOWN;
    }
}

void CKirby_cutter_attack::End()  // 结束动作
{
    // 清理工作
}

void CKirby_cutter_attack::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CKirby_cutter_attack::GetFrame()  // 获取当前动画帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
