#include "KJ.h"
#include "Scene.h"                             // 场景基类
#include "GameOutPut.h"                        // 游戏输出管理
#include "GameInput.h"                         // 游戏输入管理
#include <imm.h>                               // 输入法相关头文件
#pragma comment(lib, "imm32.lib")              // 链接输入法库

LRESULT CALLBACK WndProc(HWND hWnd,            // 窗口消息处理函数声明
    UINT message, WPARAM wParam, LPARAM lParam);

CKJ* CKJ::p = 0;                               // 静态单例指针初始化

CKJ::CKJ()                                     // 构造函数
{
    m_hWnd = 0;                                // 窗口句柄初始化为空
    m_curScene = 0;                            // 当前场景指针初始化为空
}

CKJ::CKJ(const CKJ& that)                      // 拷贝构造函数（私有，禁止拷贝）
{
}

CKJ* CKJ::GetKJ()                              // 获取单例实例
{
    if (p == 0)                                // 如果实例未创建
        p = new CKJ;                           // 创建新实例
    return p;                                  // 返回单例指针
}

void CKJ::Init(int cw, int ch, _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    if (m_hWnd) return;                        // 如果已初始化，直接返回

    // 确保窗口最小尺寸
    if (cw < 600) cw = 600;                    // 最小宽度600
    if (ch < 480) ch = 480;                    // 最小高度480

    WNDCLASSEXA wcex;                          // 窗口类结构体
    wcex.cbSize = sizeof(WNDCLASSEX);          // 结构体大小

    wcex.style = CS_HREDRAW | CS_VREDRAW;      // 窗口样式：水平和垂直重绘
    wcex.lpfnWndProc = WndProc;                // 窗口消息处理函数
    wcex.cbClsExtra = 0;                       // 额外类内存
    wcex.cbWndExtra = 0;                       // 额外窗口内存
    wcex.hInstance = hInstance;                // 应用实例句柄
    wcex.hIcon = LoadIcon(nullptr, IDI_APPLICATION); // 加载默认图标
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);    // 加载默认光标
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);  // 背景颜色
    wcex.lpszMenuName = 0;                     // 无菜单
    wcex.lpszClassName = "123";                // 窗口类名
    wcex.hIconSm = LoadIcon(nullptr, IDI_APPLICATION); // 小图标

    RegisterClassExA(&wcex);                   // 注册窗口类

    // 计算窗口居中位置
    int sw = GetSystemMetrics(SM_CXSCREEN);    // 屏幕宽度
    int sh = GetSystemMetrics(SM_CYSCREEN);    // 屏幕高度
    RECT rect =                                // 窗口矩形
    {
        (sw - cw) / 2,                         // 左上角 x
        (sh - ch) / 2,                         // 左上角 y
        cw + (sw - cw) / 2 - 1,                // 右下角 x
        ch + (sh - ch) / 2 - 1                 // 右下角 y
    };

    // 调整窗口矩形，考虑边框和标题栏
    AdjustWindowRect(&rect, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);

    // 创建窗口
    m_hWnd = CreateWindowA(wcex.lpszClassName, "星之卡比",  // 类名和窗口标题
        WS_OVERLAPPEDWINDOW, rect.left, rect.top,            // 窗口样式和位置
        rect.right - rect.left + 1,                          // 窗口宽度
        rect.bottom - rect.top + 1,                          // 窗口高度
        nullptr, nullptr, hInstance, nullptr);               // 父窗口、菜单等

    if (m_hWnd == 0)                            // 如果窗口创建失败
    {
        return;                                  // 直接返回
    }

    // 显示和更新窗口
    ShowWindow(m_hWnd, nCmdShow);
    UpdateWindow(m_hWnd);

    // 禁用输入法，避免游戏输入干扰
    ImmAssociateContext(m_hWnd, NULL);

    // 初始化输出和输入管理器
    COutput* op = COutput::GetOP();             // 获取输出管理器单例
    PGI gi = CGameInput::GetGI();               // 获取输入管理器单例
    op->Init(cw, ch, m_hWnd);                   // 初始化输出管理器
    gi->SetHWND(m_hWnd);                        // 设置输入管理器窗口句柄
}

void CKJ::Run()                                 // 游戏主循环
{
    if (m_curScene)                             // 如果当前场景存在
    {
        m_curScene->Init();                     // 初始化场景
    }

    COutput* op = COutput::GetOP();             // 获取输出管理器
    PGI gi = CGameInput::GetGI();               // 获取输入管理器
    MSG msg = {};                               // Windows 消息结构

    while (msg.message != WM_QUIT)              // 主循环直到收到退出消息
    {
        float tb = GetTickCount();              // 记录循环开始时间

        bool hasFocus = (GetForegroundWindow() == m_hWnd); // 判断窗口是否在前台

        if (hasFocus)                           // 如果窗口有焦点
        {
            op->Begin();                        // 开始绘制（清屏等）
            gi->Update();                       // 更新输入状态
        }

        // 处理 Windows 消息队列
        if (PeekMessageW(&msg, 0, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);              // 翻译消息
            DispatchMessage(&msg);               // 分发消息
        }

        if (hasFocus && m_curScene)              // 如果窗口有焦点且场景存在
        {
            m_curScene->Run();                  // 运行场景逻辑
        }

        // 场景切换逻辑
        if (hasFocus && m_Next.size() != 0)     // 如果有待切换的场景
        {
            std::map<std::string, CScene*>::iterator it;
            it = m_SMap.find(m_Next);           // 查找目标场景
            m_Next.clear();                     // 清空待切换场景名
            if (it != m_SMap.end())             // 如果找到目标场景
            {
                m_curScene->End();              // 结束当前场景
                m_curScene = it->second;        // 切换场景
                m_curScene->Init();             // 初始化新场景
            }
        }

        if (hasFocus)                           // 如果窗口有焦点
        {
            op->End();                          // 结束绘制（交换缓冲区等）
        }

        Sleep(15);                              // 控制帧率（约66 FPS）

        // 计算帧时间
        if (hasFocus)
        {
            m_dt = GetTickCount() - tb;         // 计算本帧耗时（毫秒）
            m_dt /= 1000;                       // 转换为秒
        }
        else                                    // 如果窗口失去焦点
        {
            m_dt = 0;                           // 帧时间为0，避免逻辑错误
        }
    }
}

void CKJ::End()                                 // 游戏结束，清理资源
{
    for (auto it = m_SMap.begin(); it != m_SMap.end(); ++it) // 遍历场景映射
    {
        delete it->second;                       // 删除场景对象
    }

    m_SMap.clear();                              // 清空场景映射

    m_curScene = nullptr;                        // 当前场景指针置空
}

bool CKJ::AddScene(const char* key, CScene* se) // 添加场景到管理器
{
    if (key == 0 || se == 0)                     // 如果键或场景为空
        return false;

    std::map<std::string, CScene*>::iterator it;
    it = m_SMap.find(key);                       // 查找是否已存在同名场景
    if (it != m_SMap.end())                      // 如果已存在
        return false;

    std::string str = key;                       // 转换为 std::string
    m_SMap.insert(std::pair<std::string, CScene*>(str, se)); // 插入到映射中
    return true;
}

bool CKJ::SetFirstScene(const char* key)         // 设置起始场景
{
    if (key == 0)                                // 如果键为空
        return false;

    std::map<std::string, CScene*>::iterator it;
    it = m_SMap.find(key);                       // 查找场景
    if (it == m_SMap.end())                      // 如果未找到
        return false;

    m_curScene = it->second;                     // 设置为当前场景
    return true;
}

void CKJ::SetNextScene(const char* key)          // 设置下一个要切换的场景
{
    m_Next = key;                                // 保存场景名
}

float CKJ::GetDeltaTime()                        // 获取帧时间（秒）
{
    return m_dt;                                 // 返回帧时间
}

// 窗口消息处理函数
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CLOSE:                              // 关闭窗口消息
        DestroyWindow(hWnd);                    // 销毁窗口
        return 0;
    case WM_DESTROY:                            // 窗口销毁消息
        PostQuitMessage(0);                     // 发送退出消息
        return 0;
    case WM_IME_SETCONTEXT:                     // 输入法上下文设置消息
        // 隐藏输入法组合窗口
        lParam &= ~ISC_SHOWUICOMPOSITIONWINDOW;
        return DefWindowProc(hWnd, message, wParam, lParam);
    case WM_IME_STARTCOMPOSITION:               // 输入法开始组合
    case WM_IME_COMPOSITION:                    // 输入法组合
    case WM_IME_ENDCOMPOSITION:                 // 输入法结束组合
    case WM_IME_CHAR:                           // 输入法字符
    case WM_CHAR:                               // 字符输入
        // 屏蔽所有输入法相关消息，避免干扰游戏输入
        return 0;
    }
    return DefWindowProc(hWnd, message, wParam, lParam); // 默认处理其他消息
}