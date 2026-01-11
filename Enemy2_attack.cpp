#include "Enemy2_attack.h"
#include "GameOutPut.h"
#include "GameInput.h"
#include "Animation.h"
#include "Enemy2.h"
#include "KJ.h"
#include "BarrierManager.h"
#include "Hero.h"
#include "Dart.h"
#include "EWManager.h"

CEnemy2_Attack::CEnemy2_Attack()  // 构造函数
{
    m_Ani = 0;    // 动画数组指针初始化为空
    m_ALen = 0;   // 动画数组长度初始化为0
    attackCooldown = 0;  // 冷却计数器初始化
    hasAttacked = false;  // 标记未攻击
}

CEnemy2_Attack::~CEnemy2_Attack()  // 析构函数
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;   // 否则删除整个动画数组
    }
}

void CEnemy2_Attack::Init()  // 初始化攻击动作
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

    // 加载Enemy2攻击动画的 BMP 图像（使用sir kibble的攻击素材）
    for (int i = 0; i < 3; ++i)
    {
        sprintf_s(str1, 128, "pic\\enemy\\sir kibble\\attack_0%d.bmp", i);
        sprintf_s(str2, 128, "enemy2_attack%d", i);
        op->AddBmpAndMirror(str1, str2);
    }

    // 添加右方向攻击图片资源
    op->AddPic("enemy2_attack0", "enemy2_attack0", 0, 0, 92, 88, 0x00FF00);
    op->AddPic("enemy2_attack1", "enemy2_attack1", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("enemy2_attack2", "enemy2_attack2", 0, 0, 108, 88, 0x00FF00);

    // 添加左方向攻击图片资源（镜像）
    op->AddPic("-enemy2_attack0", "-enemy2_attack0", 0, 0, 92, 88, 0x00FF00);
    op->AddPic("-enemy2_attack1", "-enemy2_attack1", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("-enemy2_attack2", "-enemy2_attack2", 0, 0, 108, 88, 0x00FF00);

    // 构建向右攻击动画序列
    m_Ani[0].AddFrame("enemy2_attack0", -5, -37, 8);  // 准备
    m_Ani[0].AddFrame("enemy2_attack1", -6, -37, 5);  // 投掷
    m_Ani[0].AddFrame("enemy2_attack2", -6, -35, 8);  // 收回

    // 构建向左攻击动画序列（镜像版）
    m_Ani[1].AddFrame("-enemy2_attack0", 5, -37, 8);
    m_Ani[1].AddFrame("-enemy2_attack1", 6, -37, 5);
    m_Ani[1].AddFrame("-enemy2_attack2", 6, -35, 8);
}

void CEnemy2_Attack::Run()  // 运行攻击逻辑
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

    // 在第二帧（投掷帧）发射飞镖
    if (m_Ani[m_curA].GetCurFrameI() == 1 && !hasAttacked)
    {
        // 创建飞镖武器
        CDart* dart = new CDart;
        BSX* dsx = dart->GetSX();
        
        // 设置飞镖初始位置（在敌人前方）
        dsx->pos.x = esx->pos.x;
        dsx->pos.y = esx->pos.y - 20;  // 稍微偏上
        
        // 设置飞镖方向
        dsx->dir = esx->dir;
        
        // 初始化飞镖
        dart->Init();
        
        // 添加到敌人武器管理器
        CEWManager* ewm = CEWManager::GetEWManager();
        ewm->AddWeapon(dart);
        
        hasAttacked = true;  // 标记已攻击
    }

    // 如果动画播放完毕，返回移动状态
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        hasAttacked = false;  // 重置攻击标记
        SetNext("enemy2_move");  // 切换回移动状态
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

void CEnemy2_Attack::End()  // 结束动作
{
    // 清理工作
}

void CEnemy2_Attack::SetNext(const char* key)  // 设置下一个动作
{
    m_tag->SetNextAct(key);
}

FRAME* CEnemy2_Attack::GetFrame()  // 获取当前动画帧信息
{
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}
