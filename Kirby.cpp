#pragma comment(lib, "msimg32.lib")          // 链接 Windows 图像处理库，用于透明贴图等
#include <SDKDDKVer.h>
#define WIN32_LEAN_AND_MEAN                 // 减少 Windows 头文件体积，加快编译速度
#include <windows.h>
#include <iostream>
#include "KJ.h"                             // 游戏引擎核心类
#include "Test.h"                           // 测试类
#include "Lobby.h"                          // 大厅场景类
#include "Level2.h"                         // 关卡2场景类
#include "Level1.h"                         // 关卡1场景类
#include "Start.h"                          // 开始场景类

HINSTANCE hInst;                            // Windows 应用程序实例句柄
ATOM                MyRegisterClass(HINSTANCE hInstance);  // 注册窗口类
BOOL                InitInstance(HINSTANCE, int);          // 初始化窗口实例
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);   // 窗口消息处理函数
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);     // “关于”对话框回调函数

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    CKJ* kj = CKJ::GetKJ();                  // 获取游戏引擎单例
    kj->Init(1000, 800, hInstance,          // 初始化引擎：窗口大小、实例、命令行等
        hPrevInstance, lpCmdLine, nCmdShow);

    kj->AddScene("lobby", new CLB);          // 注册大厅场景
    kj->AddScene("level2", new CLV2);        // 注册关卡2场景
    kj->AddScene("level1", new CLV1);        // 注册关卡1场景
    kj->AddScene("start", new CS);           // 注册开始场景
    kj->SetFirstScene("start");              // 设置起始场景为“start”

    kj->Run();                               // 启动游戏主循环

    kj->End();                               // 游戏结束，清理资源
    return 0;
}