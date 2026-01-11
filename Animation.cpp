#include "Animation.h"
#include "GameOutPut.h"

// 构造函数
CAni::CAni()
{
    // 使用vector存储动画帧
    std::vector<FRAME> m_AniV;
    m_curF = 0;      // 当前帧索引
    m_curCF = 0;     // 当前帧内计数
    m_State = A_STOP; // 动画状态：停止
    m_Size = 0;      // 动画帧数量
}

// 析构函数，释放每一帧的碰撞框资源
CAni::~CAni()
{
    for (int i = 0; i < m_Size; ++i)
    {
        if (m_AniV[i].arLen > 1)
            delete[] m_AniV[i].ar;   // 删除攻击框数组
        else if (m_AniV[i].arLen == 1)
            delete m_AniV[i].ar;
        if (m_AniV[i].drLen > 1)
            delete[] m_AniV[i].dr;   // 删除受击框数组
        else if (m_AniV[i].drLen == 1)
            delete m_AniV[i].dr;
    }
}

// 添加一帧动画
void CAni::AddFrame(const char* key, int ox, int oy, int cf)
{
    FRAME fm;
    fm.key = key;    // 图片资源键名
    fm.offx = ox;    // X轴偏移
    fm.offy = oy;    // Y轴偏移
    fm.cf = cf;      // 该帧持续计数
    fm.ar = 0;       // 攻击框初始为空
    fm.arLen = 0;
    fm.dr = 0;       // 受击框初始为空
    fm.drLen = 0;
    m_AniV.push_back(fm);  // 添加到帧向量
    m_Size += 1;
}

// 为指定帧添加攻击框
void CAni::AddAR(int f, CRect* r, int len)
{
    if (f < 0 || f >= m_Size || len < 0)
        return;
    if (len == 0)  // 如果len=0，则清除原有攻击框
    {
        len = m_AniV[f].arLen;
        if (len == 1)
            delete m_AniV[f].ar;
        else if (len > 1)
            delete[] m_AniV[f].ar;
        m_AniV[f].arLen = 0;
        m_AniV[f].ar = 0;
        return;
    }
    if (r == 0)
        return;

    // 释放原有攻击框
    if (m_AniV[f].arLen)
    {
        if (m_AniV[f].arLen == 1)
            delete m_AniV[f].ar;
        else if (m_AniV[f].arLen > 1)
            delete[] m_AniV[f].ar;
    }
    // 分配新攻击框数组
    m_AniV[f].ar = new CRect;
    for (int i = 0; i < len; ++i)
    {
        m_AniV[f].ar[i] = r[i];  // 复制碰撞框数据
    }
    m_AniV[f].arLen = len;
}

// 为指定帧添加受击框（与AddAR逻辑类似）
void CAni::AddDR(int f, CRect* r, int len)
{
    if (f < 0 || f >= m_Size)
        return;
    if (len == 0)  // 清除受击框
    {
        len = m_AniV[f].drLen;
        if (len == 1)
            delete m_AniV[f].dr;
        else if (len > 1)
            delete[] m_AniV[f].dr;
        m_AniV[f].drLen = 0;
        m_AniV[f].dr = 0;
        return;
    }
    if (r == 0)
        return;

    if (m_AniV[f].drLen)
    {
        if (m_AniV[f].drLen == 1)
            delete m_AniV[f].dr;
        else if (m_AniV[f].drLen > 1)
            delete[] m_AniV[f].dr;
    }
    m_AniV[f].dr = new CRect;
    for (int i = 0; i < len; ++i)
    {
        m_AniV[f].dr[i] = r[i];
    }
    m_AniV[f].drLen = len;
}

// 开始播放动画
void CAni::Play()
{
    m_State = A_PLAYING;
}

// 重新播放动画（从头开始）
void CAni::RePlay()
{
    m_State = A_PLAYING;
    m_curCF = 0;
    m_curF = 0;
}

// 停止动画
void CAni::Stop()
{
    m_State = A_STOP;
    m_curCF = 0;
    m_curF = 0;
}

// 暂停动画
void CAni::Pause()
{
    m_State = A_PAUSE;
}

// 初始化动画
void CAni::Init()
{
    m_loopF = -1;     // 循环帧索引，-1表示不循环
    m_State = A_STOP;
    m_curCF = 0;
    m_curF = 0;
    m_curFrame = 0;   // 当前帧指针
}

// 运行动画逻辑（每帧调用）
void CAni::Run()
{
    if (m_State == A_STOP)
    {
        m_curFrame = 0;
        return;
    }

    m_curFrame = &m_AniV[m_curF];  // 获取当前帧
    COutput* op = COutput::GetOP();
    // 绘制当前帧图片
    op->DrawPic(m_AniV[m_curF].key, &m_m);

    if (m_State == A_PAUSE)  // 暂停状态不更新帧
        return;

    m_curCF += 1;  // 增加当前帧计数
    if (m_curCF >= m_AniV[m_curF].cf)  // 如果达到该帧持续时间
    {
        m_curCF = 0;
        m_curF += 1;  // 切换到下一帧

        if (m_curF >= m_Size)  // 如果所有帧播放完毕
        {
            if (m_loopF >= 0)
                m_curF = m_loopF;  // 循环到指定帧
            else
                m_State = A_STOP;   // 停止动画
        }
        else
        {
            // 更新变换矩阵，应用下一帧的偏移
            Matrix3 m;
            m.Translate(m_AniV[m_curF].offx, m_AniV[m_curF].offy);
            m_m = m * m_m;
        }
    }
}

void CAni::End()
{
    // 动画结束处理（当前为空）
}

// 设置变换矩阵
void CAni::SetMatrix(const Matrix3* m)
{
    m_m.Translate(m_AniV[m_curF].offx, m_AniV[m_curF].offy);
    m_m *= *m;  // 应用外部变换矩阵
}

// 设置动画位置
void CAni::SetPos(int x, int y)
{
    m_m.Translate(m_AniV[m_curF].offx + x, m_AniV[m_curF].offy + y);
}

// 获取当前帧索引
int CAni::GetCurFrameI()
{
    return m_curF;
}

// 获取当前帧内部计数
int CAni::GetCurFrameCF()
{
    return m_curCF;
}

// 获取指定帧的详细信息
FRAME* CAni::GetFrameD(int f)
{
    if (f < 0 || f >= m_Size)
        return nullptr;
    return &m_AniV[f];
}

// 跳转到指定帧
void CAni::SetFrame(int f)
{
    if (f < 0)
        f = 0;
    if (f >= m_Size)
        f = m_Size - 1;
    m_curF = f;
}

// 获取动画状态
int CAni::GetState()
{
    return m_State;
}

// 获取动画总帧数
int CAni::GetSize()
{
    return m_Size;
}

// 设置循环起始帧
void CAni::SetLoopFrame(int f)
{
    if (f < 0 || f >= m_Size)
        f = -1;  // -1表示不循环
    m_loopF = f;
}