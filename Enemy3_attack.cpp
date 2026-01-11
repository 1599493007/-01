#include "Enemy3_attack.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy3.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "ChainLink.h"      // 新的链节武器类
#include "Dart.h"           // 测试用飞镖
#include "EWManager.h"

CEnemy3_Attack::CEnemy3_Attack()  // 构造函数
{
    m_Ani = 0;    // 动画数组指针初始化为空
    m_ALen = 0;   // 动画数组长度初始化为0
    hasAttacked = false;  // 标记未攻击
}

CEnemy3_Attack::~CEnemy3_Attack()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CEnemy3_Attack::Init()  // 初始化攻击动作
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

    // 加载Enemy3攻击动画的 BMP 图像（使用waddle doo的攻击素材）
    for (int i = 0; i < 5; ++i)
    {
        sprintf_s(str1, 128, "pic\\enemy\\waddle doo\\attack_0%d.bmp", i);
        sprintf_s(str2, 128, "enemy3_attack%d", i);
        op->AddBmpAndMirror(str1, str2);
    }

    // 添加右方向攻击图片资源
    op->AddPic("enemy3_attack0", "enemy3_attack0", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("enemy3_attack1", "enemy3_attack1", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("enemy3_attack2", "enemy3_attack2", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("enemy3_attack3", "enemy3_attack3", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("enemy3_attack4", "enemy3_attack4", 0, 0, 88, 72, 0x00FF00);

    // 添加左方向攻击图片资源（镜像）
    op->AddPic("-enemy3_attack0", "-enemy3_attack0", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("-enemy3_attack1", "-enemy3_attack1", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("-enemy3_attack2", "-enemy3_attack2", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("-enemy3_attack3", "-enemy3_attack3", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("-enemy3_attack4", "-enemy3_attack4", 0, 0, 88, 72, 0x00FF00);

    // 构建向右攻击动画序列
    m_Ani[0].AddFrame("enemy3_attack0", 0, -36, 6);  // 准备
    m_Ani[0].AddFrame("enemy3_attack1", 0, -36, 4);  // 蓄力
    m_Ani[0].AddFrame("enemy3_attack2", 0, -36, 3);  // 释放锁链
    m_Ani[0].AddFrame("enemy3_attack3", 0, -36, 4);  // 收回
    m_Ani[0].AddFrame("enemy3_attack4", 0, -36, 6);  // 完成

    // 构建向左攻击动画序列（镜像版）
    m_Ani[1].AddFrame("-enemy3_attack0", 0, -36, 6);
    m_Ani[1].AddFrame("-enemy3_attack1", 0, -36, 4);
    m_Ani[1].AddFrame("-enemy3_attack2", 0, -36, 3);
    m_Ani[1].AddFrame("-enemy3_attack3", 0, -36, 4);
    m_Ani[1].AddFrame("-enemy3_attack4", 0, -36, 6);
}

void CEnemy3_Attack::Run()  // 运行攻击逻辑
{
    COutput* op = COutput::GetOP();
    ESX* esx = m_tag->GetSX();    // 获取敌人状态
    CRect* r = m_tag->GetRect();  // 获取敌人碰撞矩形
    CBM* bm = CBM::GetBM();       // 获取障碍物管理器

    // 根据面向方向选择动画
    if (esx->dir == DIR_RIGHT)
        m_curA = 1;  // 向右攻击
    else if (esx->dir == DIR_LEFT)
        m_curA = 0;  // 向左攻击

    m_Ani[m_curA].SetPos(esx->pos.x, esx->pos.y);  // 设置动画位置
    m_Ani[m_curA].Run();  // 运行动画

    // 更新敌人碰撞矩形
    r->SetTag(&esx->pos.x, &esx->pos.y);
    r->SetRect(0, -36, 80, 75);
    r->Update();

    // 在第三帧（释放帧）发射锁链（由4个链节组成）
    if (m_Ani[m_curA].GetCurFrameI() == 2 && !hasAttacked)
    {
        char debugMsg[256];
        sprintf_s(debugMsg, "【调试】Enemy3开始发射锁链，位置(%.1f, %.1f)，方向(%d)\n", esx->pos.x, esx->pos.y, esx->dir);
        OutputDebugStringA(debugMsg);
        
        // 创建4个独立的链节组成完整的链条
        for (int i = 0; i < 4; ++i)
        {
            CChainLink* chainLink = new CChainLink;
            BSX* csx = chainLink->GetSX();
            
            // 位置：在Enemy3前方水平排列
            csx->pos.x = esx->pos.x + 60 + (i * 25);  // 间隔25像素
            csx->pos.y = esx->pos.y - 20;
            
            csx->dir = DIR_RIGHT;
            csx->speed = 8;
            
            chainLink->Init();
            
            CEWManager* ewm = CEWManager::GetEWManager();
            ewm->AddWeapon(chainLink);
            
            char chainMsg[256];
            sprintf_s(chainMsg, "【调试】创建链节%d，位置(%.1f, %.1f)\n", i, csx->pos.x, csx->pos.y);
            OutputDebugStringA(chainMsg);
        }
        
        hasAttacked = true;
        OutputDebugStringA("【调试】Enemy3锁链发射完成\n");
    }

    // 如果动画播放完毕，返回移动状态
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        hasAttacked = false;  // 重置攻击标记
        SetNext("enemy3_move");  // 切换回移动状态
        m_Ani[m_curA].RePlay();
    }

    // 重力模拟
    esx->curSpeed.y += esx->g * CKJ::GetKJ()->GetDeltaTime();
    if (esx->curSpeed.y >= esx->maxSpeed.y)
        esx->curSpeed.y = esx->maxSpeed.y;
    esx->pos.y += esx->curSpeed.y;

    r->Update();

    // 地面碰撞检测
    if (bm->isCollision(r, DIR_DOWN))
    {
        esx->state = DIR_IDLE;
    }
}

void CEnemy3_Attack::End()  // 结束动作
{
    // 清理工作
}

void CEnemy3_Attack::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CEnemy3_Attack::GetFrame()  // 获取当前动画帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}











