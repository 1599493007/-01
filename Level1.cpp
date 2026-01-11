#include "Level1.h"
#include "GameOutPut.h"
#include "BarrierManager.h"
#include "Barrier.h"
#include "GameInput.h"
#include "Rect.h"
#include "Animation.h"
#include "Hero.h"
#include "Enemy.h"
#include "EnemyManager.h"
#include "Enemy1.h"
#include "Enemy2.h"
#include "Enemy3.h"
#include "boss1.h"
#include "Weapon.h"
#include "HWManager.h"
#include "KJ.h"
#include "Item.h"
#include "ItemManager.h"
#include "EWManager.h"
#include "Mirror.h"
#include "SaveManager.h"

void CLV1::Init()  // 关卡1初始化
{
    SWITCH = false;  // 调试开关，默认为关闭（不显示碰撞框）

    COutput* op = COutput::GetOP();  // 获取输出管理器单例
    // 加载背景图片
    op->AddBmp("pic\\bg\\level1\\bg.bmp", "level1_bg");
    op->AddBmp("pic\\bg\\level1\\Moonlight.bmp", "level1_moon");
    // 添加图片资源到管理器
    op->AddPic("level1_bg", "level1_bg", 0, 0, 3000, 1965, 0xFFFFFF);
    op->AddPic("level1_moon", "level1_moon", 0, 0, 1800, 1200, 0xFFFFFF);

    char str1[128];
    char str2[128];
    // 加载卡比血条UI图片
    for (int i = 0; i < 2; ++i)
    {
        sprintf_s(str1, 128, "pic\\UI\\kirby\\kirbyblood_0%d.bmp", i);
        sprintf_s(str2, 128, "kirbyblood%d", i);
        op->AddBmp(str1, str2);
    }
    op->AddPic("kirbyblood0", "kirbyblood0", 0, 0, 100, 56, 0x00FF00);  // 血条背景
    op->AddPic("kirbyblood1", "kirbyblood1", 0, 0, 12, 48, 0x00FF00);   // 血条填充单元

    CBM* bm = CBM::GetBM();  // 获取障碍物管理器
    // 创建关卡中的障碍物（地面、平台、墙壁等）
    CB* bar = new CB;
    bar->SetRect(0, 1885, 3000, 200);  // 底部地面
    bar->GetRect()->SetLeft(0);
    bar->GetRect()->SetTop(1885);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(750, 1242, 600, 200);  // 平台1
    bar->GetRect()->SetLeft(750);
    bar->GetRect()->SetTop(1242);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(600, 1360, 155, 355);  // 垂直墙壁1
    bar->GetRect()->SetLeft(600);
    bar->GetRect()->SetTop(1360);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(726, 1245, 1791, 153);  // 长平台
    bar->GetRect()->SetLeft(726);
    bar->GetRect()->SetTop(1244);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(1721, 1400, 155, 242);  // 垂直墙壁2
    bar->GetRect()->SetLeft(1721);
    bar->GetRect()->SetTop(1400);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(2845, 678, 152, 1218);  // 右侧墙壁
    bar->GetRect()->SetLeft(2845);
    bar->GetRect()->SetTop(678);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(2681, 1482, 157, 35);
    bar->GetRect()->SetLeft(2681);
    bar->GetRect()->SetTop(1482);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(2522, 1245, 155, 34);
    bar->GetRect()->SetLeft(2521);
    bar->GetRect()->SetTop(1242);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(1720, 720, 156, 281);
    bar->GetRect()->SetLeft(1720);
    bar->GetRect()->SetTop(720);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(1242, 602, 1758, 114);
    bar->GetRect()->SetLeft(1242);
    bar->GetRect()->SetTop(602);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(922, 842, 155, 35);
    bar->GetRect()->SetLeft(922);
    bar->GetRect()->SetTop(842);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(1082, 602, 155, 35);
    bar->GetRect()->SetLeft(1082);
    bar->GetRect()->SetTop(602);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(602, 0, 315, 1263);
    bar->GetRect()->SetLeft(602);
    bar->GetRect()->SetTop(0);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(915, 0, 327, 114);
    bar->GetRect()->SetLeft(915);
    bar->GetRect()->SetTop(0);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(1242, 79, 474, 362);
    bar->GetRect()->SetLeft(1242);
    bar->GetRect()->SetTop(79);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(1710, 78, 1050, 198);
    bar->GetRect()->SetLeft(1710);
    bar->GetRect()->SetTop(78);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(2041, 521, 199, 79);
    bar->GetRect()->SetLeft(2041);
    bar->GetRect()->SetTop(521);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(2202, 442, 288, 81);
    bar->GetRect()->SetLeft(2202);
    bar->GetRect()->SetTop(442);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(2442, 269, 124, 173);
    bar->GetRect()->SetLeft(2442);
    bar->GetRect()->SetTop(269);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(1157, 1715, 321, 153);  // 平台
    bar->GetRect()->SetLeft(1157);
    bar->GetRect()->SetTop(1715);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(2279, 1715, 321, 153);  // 平台
    bar->GetRect()->SetLeft(2279);
    bar->GetRect()->SetTop(1715);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(1081, 1077, 321, 153);  // 平台
    bar->GetRect()->SetLeft(1081);
    bar->GetRect()->SetTop(1077);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    bar = new CB;
    bar->SetRect(2117, 1077, 321, 153);  // 平台
    bar->GetRect()->SetLeft(2117);
    bar->GetRect()->SetTop(1077);
    bar->GetRect()->Update();
    bm->AddBar(bar);

    // 创建关卡物品（镜子，用于切换到下一关）
    CIM* im = CIM::GetIM();  // 获取物品管理器
    CItem* mirror = new CMirror;  // 创建镜子物品
    ISX* isx = mirror->GetSX();
    mirror->Init();  // 初始化镜子
    isx->pos = Vector2(2350, 437);  // 设置镜子位置
    mirror->SetNextScene("level2");  // 设置触发的下一个场景
    im->AddItem(mirror);  // 将镜子添加到管理器

    // 创建敌人1
    CEM* e1m = CEM::GetEM();  // 获取敌人管理器
    CEnemy* e1 = new CEnemy1;  // 创建敌人1类型
    ESX* e1sx = e1->GetSX();
    e1sx->pos = Vector2(1160, 1720);  // 设置敌人1位置
    e1->Init();  // 初始化敌人1
    e1m->AddEnemy(e1);  // 添加到敌人管理器

    // 创建敌人2
    CEM* e2m = CEM::GetEM();
    CEnemy* e2 = new CEnemy2;  // 创建敌人2类型
    ESX* e2sx = e2->GetSX();
    e2sx->pos = Vector2(1082, 1082);  // 设置敌人2位置
    e2->Init();
    e2m->AddEnemy(e2);

    // 创建敌人3
    CEM* e3m = CEM::GetEM();
    CEnemy* e3 = new CEnemy3;  // 创建敌人3类型
    ESX* e3sx = e3->GetSX();
    e3sx->pos = Vector2(1500, 520);  // 设置敌人3位置
    e3->Init();
    e3m->AddEnemy(e3);

    // 初始化英雄
    CHero* hero = CHero::GetHero();  // 获取英雄单例
    SX* sx = hero->GetSX();
    hero->Init();  // 初始化英雄
    if (sx->pos.x == 0 && sx->pos.y == 0)  // 如果英雄位置未设置（新游戏）
    {
        sx->pos.x = 100;   // 初始位置x
        sx->pos.y = 1883;  // 初始位置y（站在地面上）
        sx->hp = 6;        // 初始生命值
    }
}

void CLV1::Run()  // 关卡1主循环
{
    static bool firstRun = true;  // 静态变量，确保只执行一次存档加载

    if (firstRun)  // 如果是第一次运行该场景
    {
        CSaveManager* saveMgr = CSaveManager::GetInstance();  // 获取存档管理器
        std::string savedScene;  // 保存的场景名
        Vector2 savedPos;        // 保存的位置

        if (saveMgr->LoadGame(savedScene, savedPos))  // 加载存档
        {
            if (savedScene == "level1")  // 如果存档是level1场景
            {
                CHero* hero = CHero::GetHero();
                SX* sx = hero->GetSX();
                sx->pos = savedPos;  // 应用存档位置
                sx->hp = 6;          // 重置生命值

                // 调试输出（在调试窗口显示位置信息）
                char debugMsg[256];
                sprintf_s(debugMsg, 256, "Level1场景应用存档位置：(%.1f,%.1f)\n",
                    savedPos.x, savedPos.y);
                OutputDebugStringA(debugMsg);
            }
        }

        firstRun = false;  // 标记已执行过存档加载
    }

    COutput* op = COutput::GetOP();
    CGameInput* gi = CGameInput::GetGI();  // 获取输入管理器
    CKJ* kj = CKJ::GetKJ();                // 获取游戏引擎

    CHero* hero = CHero::GetHero();
    SX* sx = hero->GetSX();
    CRect* hr = hero->GetRect();  // 英雄碰撞矩形

    // 计算相机偏移（使英雄保持在屏幕中心）
    int offsetX = sx->pos.x - 1000 / 2;  // 窗口宽度1000
    int offsetY = sx->pos.y - 800 / 2;   // 窗口高度800
    // 限制相机不超出地图边界
    if (offsetX < 0)
        offsetX = 0;
    else if (offsetX + 1000 - 1 >= 3000)  // 地图宽度3000
        offsetX = 3000 - 1000;
    if (offsetY < 0)
        offsetY = 0;
    else if (offsetY + 800 - 1 >= 1965)  // 地图高度1965
        offsetY = 1965 - 800;

    op->SetPos(offsetX, offsetY);  // 设置绘制偏移（相机位置）
    op->DrawPic("level1_bg", 3000 / 2, 1965 / 2);  // 绘制背景
    op->DrawYJ("level1_moon", 0, 0, LEVEL_YJ1, 0.9);  // 绘制月亮（带特效）
    // 绘制血条UI
    op->DrawUI("kirbyblood0", 80, 750);  // 血条背景
    for (int i = 0; i < sx->hp * 16;)    // 根据生命值绘制血条填充
    {
        op->DrawUI("kirbyblood1", 40 + i, 750);  // 每个生命值单元宽16像素
        i += 16;
    }

    // 运行各个管理器
    CIM* im = CIM::GetIM();
    im->Run();  // 运行物品管理器
    CEM* em = CEM::GetEM();
    em->Run();  // 运行敌人管理器

    hero->Run();  // 运行英雄逻辑

    // 限制英雄不超出地图边界
    if (sx->pos.x < 40)
        sx->pos.x = 40;
    else if (sx->pos.x > 2960)  // 3000 - 40（英雄宽度）
        sx->pos.x = 2960;
    if (sx->pos.y < 90)  // 最小高度限制
        sx->pos.y = 90;

    // 运行其他管理器
    CEWManager* ebm = CEWManager::GetEWManager();
    ebm->Run();  // 运行敌人武器管理器
    CHWManager* hbm = CHWManager::GetHWManager();
    hbm->Run();  // 运行英雄武器管理器

    // 存档功能：按下U键保存游戏
    if (gi->GetKeyState(_GI_K_U) == _KS_DC)  // 如果U键按下
    {
        CSaveManager* saveMgr = CSaveManager::GetInstance();
        saveMgr->SaveGame("level1", sx->pos);  // 保存当前场景和位置
    }

    // 调试模式：显示碰撞框
    if (SWITCH)  // 如果调试开关开启
    {
        CBM* bm = CBM::GetBM();
        int size = bm->GetSize();  // 获取障碍物数量
        bm->ReIndex();  // 重置迭代器
        for (int i = 0; i < size; ++i)
        {
            CB* bar = bm->GetCurBar();  // 获取当前障碍物
            CRect* br = bar->GetRect();
            br->Update();  // 更新矩形位置
            // 绘制障碍物碰撞框（黑色）
            op->DrawRect(br->left, br->right,
                br->top, br->bottom, RGB(0, 0, 0));
        }

        // 绘制敌人碰撞框和攻击范围
        size = em->GetSize();
        em->ReIndex();
        for (int i = 0; i < size; ++i)
        {
            CEnemy* enemy = em->GetCurEnemy();
            CRect* er = enemy->GetRect();
            er->Update();
            op->DrawRect(er->left, er->right, er->top, er->bottom, RGB(0, 255, 0));  // 绿色

            // 绘制敌人的攻击范围（如果有）
            FRAME* f = enemy->GetFrame();
            if (f)
            {
                for (int i = 0; i < f->drLen; ++i)  // drLen: 伤害范围数量
                    op->DrawRect(f->dr[i].GetX() - f->dr[i].rw / 2, f->dr[i].GetX() + f->dr[i].rw / 2,
                        f->dr[i].GetY() - f->dr[i].rh / 2, f->dr[i].GetY() + f->dr[i].rh / 2, RGB(0, 0, 255));  // 蓝色
            }
        }

        // 绘制敌人武器碰撞框
        size = ebm->GetSize();
        ebm->ReIndex();
        for (int i = 0; i < size; ++i)
        {
            CWeapon* ebullet = ebm->GetCurWeapon();
            CRect* ebr = ebullet->GetRect();
            ebr->Update();
            op->DrawRect(ebr->left, ebr->right, ebr->top, ebr->bottom, RGB(255, 0, 0));  // 红色
        }

        // 绘制英雄攻击范围
        FRAME* f = hero->GetFrame();
        if (f)
        {
            for (int i = 0; i < f->arLen; ++i)  // arLen: 攻击范围数量
                op->DrawRect(f->ar[i].GetX() - f->ar[i].rw / 2, f->ar[i].GetX() + f->ar[i].rw / 2,
                    f->ar[i].GetY() - f->ar[i].rh / 2, f->ar[i].GetY() + f->ar[i].rh / 2, RGB(255, 0, 0));  // 红色
        }

        // 绘制英雄碰撞框
        op->DrawRect(hr->left, hr->right, hr->top, hr->bottom, RGB(0, 255, 0));  // 绿色

        // 绘制英雄武器碰撞框
        size = hbm->GetSize();
        hbm->ReIndex();
        for (int i = 0; i < size; ++i)
        {
            CWeapon* bullet = hbm->GetCurWeapon();
            CRect* br = bullet->GetRect();
            br->Update();
            op->DrawRect(br->left, br->right, br->top, br->bottom, RGB(255, 0, 0));  // 红色
        }

        // 绘制物品碰撞框
        size = im->GetSize();
        im->ReIndex();
        for (int i = 0; i < size; ++i)
        {
            CItem* item = im->GetCurItem();
            CRect* ir = item->GetRect();
            ir->Update();
            op->DrawRect(ir->left, ir->right, ir->top, ir->bottom, RGB(0, 0, 255));  // 蓝色
        }
    }

    // 调试功能：按R键重置英雄位置
    if (gi->GetKeyDown(_GI_K_R))
    {
        sx->pos.x = 1905;
        sx->pos.y = 494;
        sx->hp = 6;
    }

    // 调试功能：按P键切换碰撞框显示
    if (gi->GetKeyState(_GI_K_P) == _KS_DC)  // 如果P键按下
    {
        if (SWITCH)
            SWITCH = false;  // 关闭调试显示
        else
            SWITCH = true;   // 开启调试显示
    }
}

void CLV1::End()  // 关卡1结束清理
{
    CBM* bm = CBM::GetBM();
    bm->ClearBars();  // 清除所有障碍物

    CIM* im = CIM::GetIM();
    im->ClearItems();  // 清除所有物品

    CEM* em = CEM::GetEM();
    em->ClearEnemies();  // 清除所有敌人

    CHero* hero = CHero::GetHero();
    hero->Init();  // 重置英雄状态
}