#include "Enemy1_move.h"        // 敌人1的移动行为头文件
#include "GameOutPut.h"         // 游戏输出模块
#include "GameInput.h"          // 游戏输入模块
#include "Animation.h"          // 动画系统
#include "Enemy1.h"             // 敌人1类
#include "KJ.h"                 // 时间管理类
#include "BarrierManager.h"     // 障碍物管理器
#include "Barrier.h"            // 障碍物类
#include "Hero.h"               // 英雄角色类
#include "Weapon.h"             // 武器类
#include "HWManager.h"          // 英雄武器管理器

// 构造函数：初始化动画指针和长度
CEnemy1_Move::CEnemy1_Move()
{
    m_Ani = 0;      // 初始化动画指针为空
    m_ALen = 0;     // 初始化动画数组长度为0
}

// 析构函数：释放动画资源
CEnemy1_Move::~CEnemy1_Move()
{
    if (m_Ani)      // 如果动画指针不为空
    {
        if (m_ALen == 1)
            delete m_Ani;               // 单个动画对象，直接删除
        else
            delete[] m_Ani;             // 动画数组，用 delete[] 删除
    }
}

// 初始化函数：加载敌人1的移动动画资源
void CEnemy1_Move::Init()
{
    m_curA = 0;                         // 当前动画索引设为0（默认向左）
    if (m_Ani)                          // 如果动画已初始化，直接返回
        return;

    m_ALen = 2;                         // 动画数组长度为2（左右两个方向的动画）
    m_Ani = new CAni[m_ALen];           // 动态分配动画数组

    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();                // 初始化每个动画对象

    COutput* op = COutput::GetOP();     // 获取输出系统单例
    char str1[128];                     // 用于存储文件路径
    char str2[128];                     // 用于存储资源键名

    // 加载敌人1的移动动画资源（共7帧）
    for (int i = 0; i < 7; ++i)
    {
        // 生成BMP文件名，格式：pic\enemy\enemy1\move_0X.bmp
        sprintf_s(str1, 128, "pic\\enemy\\enemy1\\move_0%d.bmp", i);
        // 生成资源键名，格式：enemy1_moveX
        sprintf_s(str2, 128, "enemy1_move%d", i);
        // 加载图片并生成镜像版本（用于左右两个方向）
        op->AddBmpAndMirror(str1, str2);
    }

    // 定义每一帧的图片裁剪区域和透明色（0x00FF00为绿色透明色）
    // 向右移动的图片资源（7帧）
    op->AddPic("enemy1_move0", "enemy1_move0", 0, 0, 76, 76, 0x00FF00);
    op->AddPic("enemy1_move1", "enemy1_move1", 0, 0, 76, 76, 0x00FF00);
    op->AddPic("enemy1_move2", "enemy1_move2", 0, 0, 76, 72, 0x00FF00);
    op->AddPic("enemy1_move3", "enemy1_move3", 0, 0, 76, 72, 0x00FF00);
    op->AddPic("enemy1_move4", "enemy1_move4", 0, 0, 88, 76, 0x00FF00);
    op->AddPic("enemy1_move5", "enemy1_move5", 0, 0, 76, 72, 0x00FF00);
    op->AddPic("enemy1_move6", "enemy1_move6", 0, 0, 76, 76, 0x00FF00);

    // 添加镜像版本（向左移动时使用）
    // 镜像图片的键名前缀为"-"，表示水平翻转
    op->AddPic("-enemy1_move0", "-enemy1_move0", 0, 0, 76, 76, 0x00FF00);
    op->AddPic("-enemy1_move1", "-enemy1_move1", 0, 0, 76, 76, 0x00FF00);
    op->AddPic("-enemy1_move2", "-enemy1_move2", 0, 0, 76, 72, 0x00FF00);
    op->AddPic("-enemy1_move3", "-enemy1_move3", 0, 0, 76, 72, 0x00FF00);
    op->AddPic("-enemy1_move4", "-enemy1_move4", 0, 0, 88, 76, 0x00FF00);
    op->AddPic("-enemy1_move5", "-enemy1_move5", 0, 0, 76, 72, 0x00FF00);
    op->AddPic("-enemy1_move6", "-enemy1_move6", 0, 0, 76, 76, 0x00FF00);

    // 构建向右移动的动画序列（动画索引0）
    // AddFrame参数：(图片键名, x偏移, y偏移, 帧持续时间)
    // 注意：向右移动的动画使用负的x偏移，表示图片向左偏移
    m_Ani[0].AddFrame("enemy1_move0", -5, -37, 4);
    m_Ani[0].AddFrame("enemy1_move1", -6, -37, 4);
    m_Ani[0].AddFrame("enemy1_move2", -6, -35, 4);
    m_Ani[0].AddFrame("enemy1_move3", -6, -35, 4);
    m_Ani[0].AddFrame("enemy1_move4", -9, -37, 4);
    m_Ani[0].AddFrame("enemy1_move5", -7, -35, 4);
    m_Ani[0].AddFrame("enemy1_move6", -7, -37, 4);

    // 构建向左移动的动画序列（动画索引1，使用镜像图片）
    // 注意：向左移动的动画使用正的x偏移，因为图片已水平翻转
    m_Ani[1].AddFrame("-enemy1_move0", 5, -37, 4);
    m_Ani[1].AddFrame("-enemy1_move1", 6, -37, 4);
    m_Ani[1].AddFrame("-enemy1_move2", 6, -35, 4);
    m_Ani[1].AddFrame("-enemy1_move3", 6, -35, 4);
    m_Ani[1].AddFrame("-enemy1_move4", 9, -37, 4);
    m_Ani[1].AddFrame("-enemy1_move5", 7, -35, 4);
    m_Ani[1].AddFrame("-enemy1_move6", 7, -37, 4);

    // 设置攻击检测区域（用于检测前方是否有障碍物）
    ESX* esx = m_tag->GetSX();  // 获取敌人的状态信息

    // 创建向右移动时的检测区域（位于敌人左侧前方）
    CRect* dr = new CRect;
    // SetRect参数：(左偏移, 上偏移, 宽度, 高度)
    dr->SetRect(-40, 100, 10, 200);          // 左偏移-40，宽度10，检测左侧前方区域
    dr->SetTag(&esx->pos.x, &esx->pos.y);   // 关联到敌人的位置，矩形会跟随敌人移动
    dr->Update();                           // 更新矩形到当前位置

    // 为向右动画的每一帧添加相同的检测区域（共7帧）
    for (int i = 0; i < 7; ++i)
        m_Ani[0].AddDR(i, dr, 1);  // AddDR参数：(帧索引, 矩形指针, 标志)

    // 创建向左移动时的检测区域（位于敌人右侧前方）
    dr = new CRect;
    dr->SetRect(40, 100, 10, 200);           // 左偏移40，检测右侧前方区域
    dr->SetTag(&esx->pos.x, &esx->pos.y);
    dr->Update();

    // 为向左动画的每一帧添加相同的检测区域
    for (int i = 0; i < 7; ++i)
        m_Ani[1].AddDR(i, dr, 1);
}

// 运行函数：每帧调用，处理敌人1的移动逻辑
void CEnemy1_Move::Run()
{
    COutput* op = COutput::GetOP();     // 获取输出系统单例
    ESX* esx = m_tag->GetSX();          // 获取敌人的状态信息
    CRect* r = m_tag->GetRect();        // 获取敌人的碰撞矩形
    CBM* bm = CBM::GetBM();             // 获取障碍物管理器单例

    // 根据移动方向选择动画索引
    if (esx->dir == DIR_RIGHT)          // 如果向右移动
        m_curA = 1;                     // 使用向右移动的动画（索引1）
    else if (esx->dir == DIR_LEFT)      // 如果向左移动
        m_curA = 0;                     // 使用向左移动的动画（索引0）

    // 设置动画位置并运行动画
    m_Ani[m_curA].SetPos(esx->pos.x, esx->pos.y);  // 设置动画位置为敌人位置
    m_Ani[m_curA].Run();                           // 运行动画逻辑

    // 如果动画播放完毕，重新播放
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_Ani[m_curA].RePlay();
    }

    // 更新敌人的碰撞矩形
    r->SetTag(&esx->pos.x, &esx->pos.y);  // 将矩形关联到敌人位置
    r->SetRect(0, -36, 80, 75);           // 设置矩形参数：左偏移0，上偏移-36，宽度80，高度75
    r->Update();                          // 更新矩形到当前位置

    // 根据方向移动敌人
    if (esx->dir == DIR_LEFT)
        esx->pos.x -= esx->maxSpeed.x;  // 向左移动，减去水平最大速度
    else
        esx->pos.x += esx->maxSpeed.x;  // 向右移动，加上水平最大速度

    r->Update();  // 移动后更新碰撞矩形位置

    // 检测与障碍物的碰撞
    if (bm->isCollision(r, esx->dir))  // 检查在当前方向上是否与障碍物碰撞
    {
        esx->curSpeed.x = 0;            // 水平速度归零
        // 碰撞后反转移动方向
        if (esx->dir == DIR_LEFT)
            esx->dir = DIR_RIGHT;       // 向左撞墙，改为向右
        else
            esx->dir = DIR_LEFT;        // 向右撞墙，改为向左
    }

    // 再次更新动画索引（方向可能因碰撞而改变）
    if (esx->dir == DIR_RIGHT)
        m_curA = 1;
    else if (esx->dir == DIR_LEFT)
        m_curA = 0;

    // 检测与英雄的碰撞
    CHero* hero = CHero::GetHero();     // 获取英雄单例
    FRAME* f = hero->GetFrame();        // 获取英雄的当前帧信息
    if (f)  // 如果英雄帧信息有效
    {
        // 检测敌人的碰撞矩形是否与英雄的帧矩形相交
        if (r->isDetected(f->ar))
        {
            // 调试绘制：在碰撞矩形周围绘制红色边框
            op->DrawRect(r->left, r->right, r->top, r->bottom, RGB(255, 0, 0));

            // 切换到敌人受伤状态A
            m_tag->SetNextAct("enemy1_damageA");

            // 重新播放当前动画
            m_Ani[m_curA].RePlay();
        }
    }

    // 检测与英雄武器的碰撞
    CHWManager* bulletm = CHWManager::GetHWManager();  // 获取英雄武器管理器
    int size = bulletm->GetSize();                     // 获取武器数量
    bulletm->ReIndex();                                // 重置武器遍历索引（从头开始）

    // 遍历所有英雄武器
    for (int i = 0; i < size; ++i)
    {
        CWeapon* bullet = bulletm->GetCurWeapon();     // 获取当前武器

        // 检测敌人的碰撞矩形是否与武器的碰撞矩形相交
        if (r->isDetected(bullet->GetRect()))
        {
            esx->hp -= 1;               // 减少敌人生命值
            esx->curSpeed.y = 0;        // 垂直速度归零（可能被击飞）

            // 切换到敌人受伤状态B
            SetNext("enemy1_damageB");

            // 重新播放当前动画
            m_Ani[m_curA].RePlay();
        }
    }

    // 重力模拟：处理敌人的垂直运动
    // 根据重力加速度更新垂直速度
    esx->curSpeed.y += esx->g * CKJ::GetKJ()->GetDeltaTime();

    // 限制最大下落速度
    if (esx->curSpeed.y >= esx->maxSpeed.y)
        esx->curSpeed.y = esx->maxSpeed.y;

    // 根据垂直速度更新垂直位置
    esx->pos.y += esx->curSpeed.y;

    // 更新碰撞矩形位置
    r->Update();

    // 检测地面碰撞
    if (bm->isCollision(r, DIR_DOWN))   // 检查下方是否有障碍物
    {
        esx->state = DIR_IDLE;          // 设置状态为闲置（站在地面上）
    }

    // 检测前方是否有障碍物（防止掉落平台边缘）
    f = m_tag->GetFrame();              // 获取敌人的当前帧信息
    if (f->dr)                          // 如果帧信息中有攻击检测区域
    {
        f->dr->Update();                // 更新检测区域位置

        int size = bm->GetSize();       // 获取障碍物数量
        bm->ReIndex();                  // 重置障碍物遍历索引

        // 遍历所有障碍物
        for (int i = 0; i < size; ++i)
        {
            CB* bar = bm->GetCurBar();   // 获取当前障碍物
            CRect* br = bar->GetRect();  // 获取障碍物的碰撞矩形

            // 如果攻击检测区域没有检测到障碍物（前方是空的）
            if (!f->dr->isDetected(br))
            {
                // 反转移动方向，防止掉落
                if (esx->dir == DIR_LEFT)
                    esx->dir = DIR_RIGHT;
                else
                    esx->dir = DIR_LEFT;
            }
        }
    }
}

// 结束函数：行为结束时的清理工作
void CEnemy1_Move::End()
{
    // 当前为空实现，可根据需要添加清理代码
}

// 设置下一个行为
void CEnemy1_Move::SetNext(const char* key)
{
    m_tag->SetNextAct(key);  // 调用父类方法设置下一个行为
}

// 获取当前帧信息
FRAME* CEnemy1_Move::GetFrame()
{
    // 返回当前动画当前帧的信息
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}