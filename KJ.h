#pragma once
class CScene;                                   // 前向声明场景类
#include <windows.h>
#include <map>
#include <string>

class CKJ                                       // 游戏引擎核心类（单例）
{
    HWND m_hWnd;                                // 窗口句柄

    std::map<std::string, CScene*> m_SMap;      // 场景映射表（场景名 -> 场景对象）
    CScene* m_curScene;                         // 当前活动场景
    std::string m_Next;                         // 下一个要切换的场景名
    static CKJ* p;                              // 静态单例指针

    CKJ();                                      // 私有构造函数（单例模式）
    CKJ(const CKJ& that);                       // 私有拷贝构造函数（禁止拷贝）

    float m_dt;                                 // 帧时间（秒）

public:
    static CKJ* GetKJ();                        // 获取单例实例

    // 初始化引擎
    void Init(int cw, int ch, _In_ HINSTANCE hInstance,
        _In_opt_ HINSTANCE hPrevInstance,
        _In_ LPWSTR    lpCmdLine,
        _In_ int       nCmdShow);

    void Run();                                 // 运行游戏主循环
    void End();                                 // 结束游戏，清理资源

    // 场景管理
    bool AddScene(const char* key, CScene* se); // 添加场景
    bool SetFirstScene(const char* key);        // 设置起始场景
    void SetNextScene(const char* key);         // 设置下一个场景

    float GetDeltaTime();                       // 获取帧时间（用于时间相关计算）
};