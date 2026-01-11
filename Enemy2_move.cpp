#include "Enemy2_move.h"        // ����2���ƶ���Ϊͷ�ļ�
#include "GameOutPut.h"         // ��Ϸ���ģ��
#include "GameInput.h"          // ��Ϸ����ģ��
#include "Animation.h"          // ����ϵͳ
#include "Enemy2.h"             // ����2��
#include "KJ.h"                 // ʱ�������
#include "BarrierManager.h"     // �ϰ��������
#include "Barrier.h"            // �ϰ�����
#include "Hero.h"               // Ӣ�۽�ɫ��
#include "Weapon.h"             // ������
#include "HWManager.h"          // Ӣ������������

// ���캯������ʼ������ָ��ͳ���
CEnemy2_Move::CEnemy2_Move()
{
    m_Ani = 0;      // ��ʼ������ָ��Ϊ��
    m_ALen = 0;     // ��ʼ���������鳤��Ϊ0
}

// �����������ͷŶ�����Դ
CEnemy2_Move::~CEnemy2_Move()
{
    if (m_Ani)      // �������ָ�벻Ϊ��
    {
        if (m_ALen == 1)
            delete m_Ani;               // ������������ֱ��ɾ��
        else
            delete[] m_Ani;             // �������飬�� delete[] ɾ��
    }
}

// ��ʼ�����������ص���2���ƶ�������Դ
void CEnemy2_Move::Init()
{
    m_curA = 0;                         // ��ǰ����������Ϊ0��Ĭ������
    if (m_Ani)                          // ��������ѳ�ʼ����ֱ�ӷ���
        return;

    m_ALen = 2;                         // �������鳤��Ϊ2��������������Ķ�����
    m_Ani = new CAni[m_ALen];           // ��̬���䶯������

    for (int i = 0; i < m_ALen; ++i)
        m_Ani[i].Init();                // ��ʼ��ÿ����������

    COutput* op = COutput::GetOP();     // ��ȡ���ϵͳ����
    char str1[128];                     // ���ڴ洢�ļ�·��
    char str2[128];                     // ���ڴ洢��Դ����

    // ���ص���2���ƶ�������Դ����4֡��������Ϊ"sir kibble"��
    for (int i = 0; i < 4; ++i)
    {
        // ����BMP�ļ�������ʽ��pic\enemy\sir kibble\move_0X.bmp
        sprintf_s(str1, 128, "pic\\enemy\\sir kibble\\move_0%d.bmp", i);
        // ������Դ��������ʽ��enemy2_moveX
        sprintf_s(str2, 128, "enemy2_move%d", i);
        // ����ͼƬ�����ɾ���汾������������������
        op->AddBmpAndMirror(str1, str2);
    }

    // ����ÿһ֡��ͼƬ�ü������͸��ɫ��0x00FF00Ϊ��ɫ͸��ɫ��
    // �����ƶ���ͼƬ��Դ��4֡��
    op->AddPic("enemy2_move0", "enemy2_move0", 0, 0, 92, 88, 0x00FF00);
    op->AddPic("enemy2_move1", "enemy2_move1", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("enemy2_move2", "enemy2_move2", 0, 0, 108, 88, 0x00FF00);
    op->AddPic("enemy2_move3", "enemy2_move3", 0, 0, 88, 72, 0x00FF00);

    // ��Ӿ���汾�������ƶ�ʱʹ�ã�
    // ����ͼƬ�ļ���ǰ׺Ϊ"-"����ʾˮƽ��ת
    op->AddPic("-enemy2_move0", "-enemy2_move0", 0, 0, 92, 88, 0x00FF00);
    op->AddPic("-enemy2_move1", "-enemy2_move1", 0, 0, 88, 72, 0x00FF00);
    op->AddPic("-enemy2_move2", "-enemy2_move2", 0, 0, 108, 88, 0x00FF00);
    op->AddPic("-enemy2_move3", "-enemy2_move3", 0, 0, 88, 72, 0x00FF00);

    // ���������ƶ��Ķ������У���������0��
    // AddFrame������(ͼƬ����, xƫ��, yƫ��, ֡����ʱ��)
    // ע�⣺�����ƶ��Ķ���ʹ�ø���xƫ�ƣ���ʾͼƬ����ƫ��
    m_Ani[0].AddFrame("enemy2_move0", -5, -37, 4);
    m_Ani[0].AddFrame("enemy2_move1", -6, -37, 4);
    m_Ani[0].AddFrame("enemy2_move2", -6, -35, 4);
    m_Ani[0].AddFrame("enemy2_move3", -6, -35, 4);

    // ���������ƶ��Ķ������У���������1��ʹ�þ���ͼƬ��
    // ע�⣺�����ƶ��Ķ���ʹ������xƫ�ƣ���ΪͼƬ��ˮƽ��ת
    m_Ani[1].AddFrame("-enemy2_move0", 5, -37, 4);
    m_Ani[1].AddFrame("-enemy2_move1", 6, -37, 4);
    m_Ani[1].AddFrame("-enemy2_move2", 6, -35, 4);
    m_Ani[1].AddFrame("-enemy2_move3", 6, -35, 4);

    // ���ù�������������ڼ��ǰ���Ƿ����ϰ��
    ESX* esx = m_tag->GetSX();  // ��ȡ���˵�״̬��Ϣ

    // ���������ƶ�ʱ�ļ������λ�ڵ������ǰ����
    CRect* dr = new CRect;
    // SetRect������(��ƫ��, ��ƫ��, ���, �߶�)
    dr->SetRect(-40, 100, 10, 200);          // ��ƫ��-40�����10��������ǰ������
    dr->SetTag(&esx->pos.x, &esx->pos.y);   // ���������˵�λ�ã����λ��������ƶ�
    dr->Update();                           // ���¾��ε���ǰλ��

    // Ϊ���Ҷ�����ÿһ֡�����ͬ�ļ�����򣨹�4֡��
    m_Ani[0].AddDR(0, dr, 1);  // ��0֡
    m_Ani[0].AddDR(1, dr, 1);  // ��1֡
    m_Ani[0].AddDR(2, dr, 1);  // ��2֡
    m_Ani[0].AddDR(3, dr, 1);  // ��3֡

    // ���������ƶ�ʱ�ļ������λ�ڵ����Ҳ�ǰ����
    dr = new CRect;
    dr->SetRect(40, 100, 10, 200);           // ��ƫ��40������Ҳ�ǰ������
    dr->SetTag(&esx->pos.x, &esx->pos.y);
    dr->Update();

    // Ϊ���󶯻���ÿһ֡�����ͬ�ļ������
    m_Ani[1].AddDR(0, dr, 1);
    m_Ani[1].AddDR(1, dr, 1);
    m_Ani[1].AddDR(2, dr, 1);
    m_Ani[1].AddDR(3, dr, 1);
}

// ���к�����ÿ֡���ã��������2���ƶ��߼�
void CEnemy2_Move::Run()
{
    COutput* op = COutput::GetOP();     // ��ȡ���ϵͳ����
    ESX* esx = m_tag->GetSX();          // ��ȡ���˵�״̬��Ϣ
    CRect* r = m_tag->GetRect();        // ��ȡ���˵���ײ����
    CBM* bm = CBM::GetBM();             // ��ȡ�ϰ������������

    // �����ƶ�����ѡ�񶯻�����
    if (esx->dir == DIR_RIGHT)          // ��������ƶ�
        m_curA = 1;                     // ʹ�������ƶ��Ķ���������1��
    else if (esx->dir == DIR_LEFT)      // ��������ƶ�
        m_curA = 0;                     // ʹ�������ƶ��Ķ���������0��

    // ���ö���λ�ò����ж���
    m_Ani[m_curA].SetPos(esx->pos.x, esx->pos.y);  // ���ö���λ��Ϊ����λ��
    m_Ani[m_curA].Run();                           // ���ж����߼�

    // �������������ϣ����²���
    if (m_Ani[m_curA].GetState() == A_STOP)
    {
        m_Ani[m_curA].RePlay();
    }

    // ���µ��˵���ײ����
    r->SetTag(&esx->pos.x, &esx->pos.y);  // �����ι���������λ��
    r->SetRect(0, -36, 80, 75);           // ���þ��β�������ƫ��0����ƫ��-36�����80���߶�75
    r->Update();                          // ���¾��ε���ǰλ��

    // ���ݷ����ƶ�����
    if (esx->dir == DIR_LEFT)
        esx->pos.x -= esx->maxSpeed.x;  // �����ƶ�����ȥˮƽ����ٶ�
    else
        esx->pos.x += esx->maxSpeed.x;  // �����ƶ�������ˮƽ����ٶ�

    r->Update();  // �ƶ��������ײ����λ��

    // ������ϰ������ײ
    if (bm->isCollision(r, esx->dir))  // ����ڵ�ǰ�������Ƿ����ϰ�����ײ
    {
        esx->curSpeed.x = 0;            // ˮƽ�ٶȹ���
        // ��ײ��ת�ƶ�����
        if (esx->dir == DIR_LEFT)
            esx->dir = DIR_RIGHT;       // ����ײǽ����Ϊ����
        else
            esx->dir = DIR_LEFT;        // ����ײǽ����Ϊ����
    }

    // �ٴθ��¶��������������������ײ���ı䣩
    if (esx->dir == DIR_RIGHT)
        m_curA = 1;
    else if (esx->dir == DIR_LEFT)
        m_curA = 0;

    // �����Ӣ�۵���ײ
    CHero* hero = CHero::GetHero();     // ��ȡӢ�۵���
    SX* hsx = hero->GetSX();            // ��ȡӢ�۵�״̬
    FRAME* f = hero->GetFrame();        // ��ȡӢ�۵ĵ�ǰ֡��Ϣ
    
    // �����������Ƿ��ڹ�����Χ�ڣ�ˮƽ����300�������ڣ�
    float distanceX = abs(hsx->pos.x - esx->pos.x);
    float distanceY = abs(hsx->pos.y - esx->pos.y);
    
    // �����������ڹ�����Χ�ڣ�ˮƽ300�������ֱ100�������л�����״̬
    if (distanceX < 300 && distanceY < 100)
    {
        // ���������򳯵�����
        if (hsx->pos.x > esx->pos.x)
            esx->dir = DIR_RIGHT;
        else
            esx->dir = DIR_LEFT;
            
        // �л�����״̬
        m_tag->SetNextAct("enemy2_attack");
        m_Ani[m_curA].RePlay();
        return;  // ֱ�ӷ��أ�����ִ�к����ƶ��߼�
    }
    
    if (f)  // ���Ӣ��֡��Ϣ��Ч
    {
        // �����˵���ײ�����Ƿ���Ӣ�۵�֡�����ཻ
        if (r->isDetected(f->ar))
        {
            // ���Ի��ƣ�����ײ������Χ���ƺ�ɫ�߿�
            op->DrawRect(r->left, r->right, r->top, r->bottom, RGB(255, 0, 0));

            // �л�����������״̬A
            m_tag->SetNextAct("enemy2_damageA");

            // ���²��ŵ�ǰ����
            m_Ani[m_curA].RePlay();
        }
    }

    // �����Ӣ����������ײ
    CHWManager* bulletm = CHWManager::GetHWManager();  // ��ȡӢ������������
    int size = bulletm->GetSize();                     // ��ȡ��������
    bulletm->ReIndex();                                // ��������������������ͷ��ʼ��

    // ��������Ӣ������
    for (int i = 0; i < size; ++i)
    {
        CWeapon* bullet = bulletm->GetCurWeapon();     // ��ȡ��ǰ����

        // �����˵���ײ�����Ƿ�����������ײ�����ཻ
        if (r->isDetected(bullet->GetRect()))
        {
            esx->hp -= 1;               // ���ٵ�������ֵ
            esx->curSpeed.y = 0;        // ��ֱ�ٶȹ��㣨���ܱ����ɣ�

            // �л�����������״̬B
            SetNext("enemy2_damageB");

            // ���²��ŵ�ǰ����
            m_Ani[m_curA].RePlay();
        }
    }

    // ����ģ�⣺������˵Ĵ�ֱ�˶�
    // �����������ٶȸ��´�ֱ�ٶ�
    esx->curSpeed.y += esx->g * CKJ::GetKJ()->GetDeltaTime();

    // ������������ٶ�
    if (esx->curSpeed.y >= esx->maxSpeed.y)
        esx->curSpeed.y = esx->maxSpeed.y;

    // ���ݴ�ֱ�ٶȸ��´�ֱλ��
    esx->pos.y += esx->curSpeed.y;

    // ������ײ����λ��
    r->Update();

    // ��������ײ
    if (bm->isCollision(r, DIR_DOWN))   // ����·��Ƿ����ϰ���
    {
        esx->state = DIR_IDLE;          // ����״̬Ϊ���ã�վ�ڵ����ϣ�
    }

    // ���ǰ���Ƿ����ϰ����ֹ����ƽ̨��Ե��
    f = m_tag->GetFrame();              // ��ȡ���˵ĵ�ǰ֡��Ϣ
    if (f->dr)                          // ���֡��Ϣ���й����������
    {
        f->dr->Update();                // ���¼������λ��

        int size = bm->GetSize();       // ��ȡ�ϰ�������
        bm->ReIndex();                  // �����ϰ����������

        // ���������ϰ���
        for (int i = 0; i < size; ++i)
        {
            CB* bar = bm->GetCurBar();   // ��ȡ��ǰ�ϰ���
            CRect* br = bar->GetRect();  // ��ȡ�ϰ������ײ����

            // ��������������û�м�⵽�ϰ��ǰ���ǿյģ�
            if (!f->dr->isDetected(br))
            {
                // ��ת�ƶ����򣬷�ֹ����
                if (esx->dir == DIR_LEFT)
                    esx->dir = DIR_RIGHT;
                else
                    esx->dir = DIR_LEFT;
            }
        }
    }
}

// ������������Ϊ����ʱ��������
void CEnemy2_Move::End()
{
    // ��ǰΪ��ʵ�֣��ɸ�����Ҫ����������
}

// ������һ����Ϊ
void CEnemy2_Move::SetNext(const char* key)
{
    m_tag->SetNextAct(key);  // ���ø��෽��������һ����Ϊ
}

// ��ȡ��ǰ֡��Ϣ
FRAME* CEnemy2_Move::GetFrame()
{
    // ���ص�ǰ������ǰ֡����Ϣ
    return m_Ani[m_curA].GetFrameD(m_Ani[m_curA].GetCurFrameI());
}