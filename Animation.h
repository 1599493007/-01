#pragma once
#include "Rect.h"
#include "Matrix3.h"
#include <vector>
#include <string>

// 动画状态宏定义
#define A_STOP      0  // 停止
#define A_PLAYING   1  // 播放中
#define A_PAUSE     2  // 暂停

// 动画帧结构体
struct FRAME
{
    const char* key;   // 图片资源键名
    int offx;          // X轴偏移
    int offy;          // Y轴偏移
    unsigned int cf;   // 帧持续时间（计数）
    CRect* ar;         // 攻击框数组指针
    int arLen;         // 攻击框数量
    CRect* dr;         // 受击框数组指针
    int drLen;         // 受击框数量
};

// 动画管理类
class CAni
{
    std::vector<FRAME> m_AniV;  // 动画帧序列
    int m_curF;                 // 当前帧索引
    int m_curCF;                // 当前帧内计数
    int m_State;                // 动画状态
    int m_Size;                 // 总帧数
    int m_loopF;                // 循环起始帧索引（-1表示不循环）
    FRAME* m_curFrame;          // 当前帧指针
    Matrix3 m_m;                // 变换矩阵（用于位置和偏移）

public:
    CAni();
    ~CAni();

    // 帧管理
    void AddFrame(const char* key, int ox, int oy, int cf);
    void AddAR(int f, CRect* r, int len);  // 添加攻击框
    void AddDR(int f, CRect* r, int len);  // 添加受击框

    // 状态控制
    void Play();      // 播放
    void RePlay();    // 重新播放
    void Stop();      // 停止
    void Pause();     // 暂停

    // 生命周期
    void Init();      // 初始化
    void Run();       // 每帧运行
    void End();       // 结束

    // 变换与查询
    void SetMatrix(const Matrix3* m);
    void SetPos(int x, int y);
    int GetCurFrameI();       // 获取当前帧索引
    int GetCurFrameCF();      // 获取当前帧计数
    FRAME* GetFrameD(int f);  // 获取指定帧数据
    void SetFrame(int f);     // 设置当前帧
    int GetState();           // 获取动画状态
    int GetSize();            // 获取总帧数
    void SetLoopFrame(int f); // 设置循环帧
};