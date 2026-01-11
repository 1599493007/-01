#include "kirby_absorb.h"
#include "GameOutPut.h"                      // 游戏输出管理（图像绘制）
#include "GameInput.h"                       // 游戏输入管理（键盘、鼠标）
#include "Animation.h"                       // 动画系统
#include "Hero.h"                            // 英雄角色基类
#include "KJ.h"                              // 游戏引擎核心
#include "BarrierManager.h"                  // 障碍物管理
#include "Enemy.h"                           // 敌人基类
#include "EnemyManager.h"                    // 敌人生成与管理
#include "EWManager.h"                       // 敌人武器管理

CKirby_absorb::CKirby_absorb()
{
    m_Ani = 0;                               // 动画数组指针初始化为空
    m_ALen = 0;                              // 动画数组长度初始化为0
}

CKirby_absorb::~CKirby_absorb()
{
    if (m_Ani)
    {
        if (m_ALen == 1)
            delete m_Ani;                     // 如果只有一个动画，直接删除
        else
            delete[] m_Ani;                   // 否则删除整个动画数组
    }
}

void CKirby_absorb::Init()
{
    count = 0;                                // 计数器，用于控制吸收动作持续时间
    m_curA = 0;                               // 当前动画索引（0向右，1向左）
    if (m_Ani) return;                        // 如果已初始化，直接返回

    m_ALen = 4;                               // 动画数组长度：0右吸、1左吸、2右吸特效、3左吸特效
    m_Ani = new CAni[m_ALen];                 // 动态分配动画数组
    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();                      // 初始化每个动画对象

    COutput* op = COutput::GetOP();           // 获取输出管理器单例
    char str1[128];
    char str2[128];

    // 加载吸收动作的 BMP 图像，并生成正反两个版本
    for (int i = 0; i < 10; ++i)
    {
        sprintf_s(str1, 128, "pic\\kirby\\kirby_absorb\\absorb_0%d.bmp", i);
        sprintf_s(str2, 128, "kirby_absorb%d", i);
        op->AddBmpAndMirror(str1, str2);      // 加载并镜像（用于向左动画）
    }

    // 为每个吸收帧添加图片资源（右方向）
    op->AddPic("kirby_absorb0", "kirby_absorb0", 0, 0, 88, 72, 0x00FF00);
    // ... 省略类似代码，直到 kirby_absorb9

    // 为每个吸收帧添加图片资源（左方向，镜像版本）
    op->AddPic("-kirby_absorb0", "-kirby_absorb0", 0, 0, 88, 72, 0x00FF00);
    // ... 省略类似代码，直到 -kirby_absorb9

    // 构建向右吸收动画序列
    m_Ani[0].AddFrame("kirby_absorb0", 0, -35, 1);   // 帧名，x偏移，y偏移，持续时间
    // ... 添加 kirby_absorb1 到 kirby_absorb9
    m_Ani[0].SetLoopFrame(8);                 // 设置循环帧索引（从第8帧开始循环）

    // 构建向左吸收动画序列（镜像版）
    m_Ani[1].AddFrame("-kirby_absorb0", 0, -35, 1);
    // ... 添加 -kirby_absorb1 到 -kirby_absorb9
    m_Ani[1].SetLoopFrame(8);

    // 加载吸收特效图像（如气流、粒子效果）
    for (int i = 0; i < 4; ++i)
    {
        sprintf_s(str1, 128, "pic\\kirby\\kirby_absorb\\TX_0%d.bmp", i);
        sprintf_s(str2, 128, "absorbTX%d", i);
        op->AddBmpAndMirror(str1, str2);
    }
    // 为特效添加图片资源（右方向）
    op->AddPic("absorbTX0", "absorbTX0", 0, 0, 120, 304, 0x00FF00);
    // ... 省略 absorbTX1 到 absorbTX3

    // 为特效添加图片资源（左方向，镜像版）
    op->AddPic("-absorbTX0", "-absorbTX0", 0, 0, 120, 304, 0x00FF00);
    // ... 省略 -absorbTX1 到 -absorbTX3

    // 构建向右吸收特效动画
    m_Ani[2].AddFrame("absorbTX0", 230, -67, 1);
    m_Ani[2].AddFrame("absorbTX1", 206, -62, 1);
    m_Ani[2].AddFrame("absorbTX2", 128, -49, 1);
    m_Ani[2].AddFrame("absorbTX3", 61, -45, 1);

    // 构建向左吸收特效动画
    m_Ani[3].AddFrame("-absorbTX0", -230, -67, 1);
    m_Ani[3].AddFrame("-absorbTX1", -206, -62, 1);
    m_Ani[3].AddFrame("-absorbTX2", -128, -49, 1);
    m_Ani[3].AddFrame("-absorbTX3", -61, -45, 1);

    // 创建攻击范围矩形（用于碰撞检测）
    CRect* ar = new CRect;
    SX* sx = m_tag->GetSX();                  // 获取角色状态
    ar->SetRect(150, -50, 250, 150);          // 设置矩形范围（相对位置）
    ar->SetTag(&sx->pos.x, &sx->pos.y);       // 绑定到角色位置
    ar->Update();                             // 更新矩形位置
    // 为动画第2到9帧添加攻击范围
    m_Ani[0].AddAR(2, ar, 1);
    // ... 省略第3到9帧

    // 创建向左攻击范围矩形
    ar = new CRect;
    ar->SetTag(&sx->pos.x, &sx->pos.y);
    ar->SetRect(-150, -50, 250, 150);
    ar->SetLeft(-150);
    ar->SetTop(-50);
    ar->Update();
    // 为向左动画第2到9帧添加攻击范围
    m_Ani[1].AddAR(2, ar, 1);
    // ... 省略第3到9帧
}

void CKirby_absorb::Run()
{
    CGameInput* gi = CGameInput::GetGI();     // 获取输入管理器
    COutput* op = COutput::GetOP();           // 获取输出管理器
    SX* sx = m_tag->GetSX();                  // 获取角色状态
    CRect* r = m_tag->GetRect();              // 获取角色碰撞矩形
    FRAME* f = m_tag->GetFrame();             // 获取当前动画帧信息
    CBM* bm = CBM::GetBM();                   // 获取障碍物管理器
    CEM* em = CEM::GetEM();                   // 获取敌人管理器
    CEWManager* ebm = CEWManager::GetEWManager(); // 获取敌人武器管理器

    // 根据角色方向或面向决定当前动画索引
    if (sx->dir == DIR_RIGHT)
        m_curA = 0;
    else if (sx->dir == DIR_LEFT)
        m_curA = 1;
    else if (sx->face == RIGHT)
        m_curA = 0;
    else if (sx->face == LEFT)
        m_curA = 1;

    m_Ani[m_curA].SetPos(sx->pos.x, sx->pos.y); // 设置动画位置
    m_Ani[m_curA].Run();                        // 运行动画
    if (m_Ani[m_curA].GetState() == A_STOP)     // 如果动画停止，重新播放
    {
        m_Ani[m_curA].RePlay();
    }

    // 如果动画播放到第2帧之后，显示吸收特效
    if (m_Ani[m_curA].GetCurFrameI() > 2)
    {
        m_Ani[m_curA + 2].SetPos(sx->pos.x, sx->pos.y);
        m_Ani[m_curA + 2].Run();
        if (m_Ani[m_curA + 2].GetState() == A_STOP)
        {
            m_Ani[m_curA + 2].RePlay();
        }
    }

    // 更新角色碰撞矩形
    r->SetTag(&sx->pos.x, &sx->pos.y);
    r->SetRect(0, -36, 80, 75);
    r->Update();

    // 计时器：如果吸收时间超过30帧，切换到“吸收结束”动作
    count += 1;
    if (count > 30)
    {
        count = 0;
        m_tag->SetNextAct("kirby_absorbover");
        m_Ani[m_curA].RePlay();
    }

    // 检测攻击范围内是否有敌人
    int index = -1;
    if (f->ar)                                  // 如果当前帧有攻击范围
    {
        f->ar->Update();                        // 更新攻击范围位置
        index = em->isDamage(f->ar);            // 检测敌人是否在攻击范围内
        if (index != -1)                        // 如果检测到敌人
        {
            CEnemy* enemy = em->GetEnemy(index);
            if (!enemy->isAct())                // 如果敌人可被吸收
            {
                count = 0;                      // 重置计时器
                m_tag->SetNextAct("kirby_eat"); // 切换到“吃”动作
                m_Ani[m_curA].RePlay();
            }
        }
    }

    // 如果按下左右方向键，切换到行走状态
    if (gi->GetKeyDown(_GI_K_A) || gi->GetKeyDown(_GI_K_D))
    {
        if (gi->GetKeyDown(_GI_K_A))
            sx->dir = DIR_LEFT;
        else if (gi->GetKeyDown(_GI_K_D))
            sx->dir = DIR_RIGHT;
        count = 0;
        m_tag->SetNextAct("kirby_walk");
        m_Ani[m_curA].RePlay();
    }
    // 如果松开吸收键（J），且未吸收到敌人，则切换到待机状态
    else if (gi->GetKeyDown(_GI_K_J) == false)
    {
        if (index != -1)                        // 如果吸收到敌人
        {
            if (m_Ani[m_curA].GetState() == A_STOP)
            {
                count = 0;
                m_tag->SetNextAct("kirby_idle");
                m_Ani[m_curA].RePlay();
            }
        }
        else                                    // 如果未吸收到敌人
        {
            count = 0;
            m_tag->SetNextAct("kirby_idle");
            m_Ani[m_curA].RePlay();
        }
    }

    // 碰撞检测：与障碍物碰撞时停止水平移动
    r->Update();
    if (bm->isCollision(r, sx->dir))
    {
        sx->curSpeed.x = 0;
        sx->dir = 5;                            // 方向设为无意义值，避免重复检测
    }

    // 垂直碰撞检测：模拟重力下落
    sx->pos.y += 1;                             // 模拟下落
    r->Update();
    if (bm->isCollision(r, DIR_DOWN))           // 如果碰撞到地面
    {
        sx->state = DIR_IDLE;                   // 状态设为待机
    }
    else                                        // 如果悬空
    {
        sx->state = DIR_DOWN;                   // 状态设为下落
        m_tag->SetNextAct("kirby_down");        // 切换到下落动作
        m_Ani[m_curA].RePlay();
    }

    // 检测是否被敌人武器击中
    if (sx->invincibleFrames <= 0 && ebm->isDetected(r))
    {
        sx->hp -= 1;                            // 减少生命值
        sx->invincibleFrames = 60;              // 设置无敌帧
        SetNext("kirby_damage");                // 切换到受伤动作
        m_Ani[m_curA].RePlay();
    }
}

void CKirby_absorb::End()
{
    // 清理工作（此处为空，可能由析构函数处理）
}

void CKirby_absorb::SetNext(const char* key)
{
    m_tag->SetNextAct(key);                     // 设置下一个动作
}

FRAME* CKirby_absorb::GetFrame()
{
    // 获取当前动画帧的详细信息
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}